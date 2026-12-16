#include "updater.h"

#include <QCoreApplication>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QThreadPool>
#include <QRunnable>
#include <QMutex>
#include <QAtomicInteger>
#include <QRegularExpression>
#include <QTextDocumentFragment>
#include <QUrl>
#include <QXmlStreamReader>

#include "utils.h"

namespace {
// Release 正文是否只有 GitHub 自动生成的 "Full Changelog" 占位（没有实际更新条目）
bool bodyHasOnlyChangelogPlaceholder(const QString& body) {
    const QString t = body.trimmed();
    if (t.isEmpty())
        return true;
    const QStringList lines = t.split(QLatin1Char('\n'));
    for (const QString& line : lines) {
        const QString s = line.trimmed();
        if (s.isEmpty())
            continue;
        if (!s.contains(QStringLiteral("Full Changelog"), Qt::CaseInsensitive))
            return false;
    }
    return true;
}

// 从占位正文里提取比较范围（如 "v2.5.2...v2.5.3"）
QString extractCompareSpec(const QString& body) {
    QRegularExpression urlRe(QStringLiteral("compare/([^\\s)\\]\"'<>]+)"));
    const auto um = urlRe.match(body);
    if (um.hasMatch())
        return um.captured(1);
    QRegularExpression rangeRe(
        QStringLiteral("([A-Za-z0-9][A-Za-z0-9._-]*\\.\\.\\.[A-Za-z0-9][A-Za-z0-9._-]*)"));
    const auto rm = rangeRe.match(body);
    return rm.hasMatch() ? rm.captured(1) : QString();
}

// 将 GitHub compare API 返回的 commits 转成简洁的更新条目
QString notesFromCompareJson(const QByteArray& data) {
    const QJsonObject root = QJsonDocument::fromJson(data).object();
    const QJsonArray commits = root.value(QStringLiteral("commits")).toArray();
    QStringList lines;
    for (const QJsonValue& cv : commits) {
        const QJsonObject co = cv.toObject();
        const QString msg =
            co.value(QStringLiteral("commit")).toObject().value(QStringLiteral("message")).toString();
        const QString subject = msg.section(QLatin1Char('\n'), 0, 0).trimmed();
        if (subject.isEmpty() || subject.startsWith(QStringLiteral("Merge "), Qt::CaseInsensitive))
            continue;
        const QString line = QStringLiteral("- ") + subject;
        if (!lines.contains(line))
            lines.append(line);
    }
    return lines.join(QLatin1Char('\n'));
}
} // namespace

// ================= UpdateChecker =================

UpdateChecker::UpdateChecker(QObject* parent) : QObject(parent) {}

void UpdateChecker::check(bool manual) {
    if (m_reply)
        return;   // 上一次检查还在进行
    m_manual = manual;
    m_lastError.clear();
    QNetworkRequest req{QUrl(sjj::UPDATE_CHECK_URL)};
    req.setRawHeader("User-Agent", QStringLiteral("SuperCOM/%1").arg(APP_VERSION).toUtf8());
    req.setRawHeader("Accept", "application/vnd.github+json");
    m_reply = m_nam.get(req);
    connect(m_reply, &QNetworkReply::finished, this, &UpdateChecker::onFinished);
}

void UpdateChecker::onFinished() {
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply)
        return;
    m_reply = nullptr;
    bool manual = m_manual;
    QVariantMap info;
    if (reply->error() != QNetworkReply::NoError) {
        const int httpStatus =
            reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        m_lastError = reply->errorString();
        if (httpStatus > 0)
            m_lastError += QStringLiteral(" (HTTP %1)").arg(httpStatus);
    } else {
        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        const QJsonObject o = doc.object();
        QString tag = o.value(QStringLiteral("tag_name")).toString();
        if (!tag.isEmpty()) {
            QString latest = tag;
            latest.remove(QRegularExpression(QStringLiteral("^[vV]")));
            info[QStringLiteral("latest")] = latest;
            info[QStringLiteral("tag")] = tag;
            QString html = o.value(QStringLiteral("html_url")).toString();
            if (html.isEmpty())
                html = QStringLiteral("https://github.com/%1/releases").arg(sjj::GITHUB_REPO);
            info[QStringLiteral("html_url")] = html;
            info[QStringLiteral("name")] = o.value(QStringLiteral("name")).toString();
            info[QStringLiteral("body")] = o.value(QStringLiteral("body")).toString();
            // release 附件里的 exe 下载地址（自动更新用）
            QString exeUrl;
            const QJsonArray assets = o.value(QStringLiteral("assets")).toArray();
            for (const QJsonValue& v : assets) {
                const QJsonObject a = v.toObject();
                if (a.value(QStringLiteral("name")).toString().toLower()
                    == QStringLiteral("supercom.exe")) {
                    exeUrl = a.value(QStringLiteral("browser_download_url")).toString();
                    break;
                }
            }
            info[QStringLiteral("exe_url")] = exeUrl;
        }
        if (tag.isEmpty())
            m_lastError = QStringLiteral("响应中缺少版本信息（tag_name）");
    }
    reply->deleteLater();
    if (info.isEmpty()) {
        // API 失败（常见：TUN/共享代理出口触发 GitHub 匿名 API 限流 403）
        // 自动回退到 Releases Atom 源（无 API 配额限制）
        requestAtomFallback();
        return;
    }
    // 发布说明只是 "Full Changelog: ..." 占位时，改从 compare 提交记录生成实际更新内容
    if (bodyHasOnlyChangelogPlaceholder(info.value(QStringLiteral("body")).toString())) {
        requestCompareFallback(info);
        return;
    }
    emit resultReady(info, manual);
}

void UpdateChecker::requestCompareFallback(const QVariantMap& info) {
    const QString spec =
        extractCompareSpec(info.value(QStringLiteral("body")).toString());
    if (spec.isEmpty()) {
        // 没有可用的比较范围，保留原信息（避免卡住流程）
        const bool manual = m_manual;
        emit resultReady(info, manual);
        return;
    }
    m_pendingInfo = info;
    QNetworkRequest req{QUrl(QStringLiteral("https://api.github.com/repos/%1/compare/%2")
                                 .arg(sjj::GITHUB_REPO, spec))};
    req.setRawHeader("User-Agent", QStringLiteral("SuperCOM/%1").arg(APP_VERSION).toUtf8());
    req.setRawHeader("Accept", "application/vnd.github+json");
    m_reply = m_nam.get(req);
    connect(m_reply, &QNetworkReply::finished, this, &UpdateChecker::onCompareFinished);
}

void UpdateChecker::onCompareFinished() {
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply)
        return;
    m_reply = nullptr;
    QVariantMap info = m_pendingInfo;
    m_pendingInfo.clear();
    if (reply->error() == QNetworkReply::NoError) {
        const QString notes = notesFromCompareJson(reply->readAll());
        if (!notes.isEmpty())
            info[QStringLiteral("body")] = notes;
    }
    reply->deleteLater();
    emit resultReady(info, m_manual);
}

void UpdateChecker::requestAtomFallback() {
    QNetworkRequest req{QUrl(sjj::UPDATE_ATOM_URL)};
    req.setRawHeader("User-Agent", QStringLiteral("SuperCOM/%1").arg(APP_VERSION).toUtf8());
    req.setRawHeader("Accept", "application/atom+xml, application/xml;q=0.9, */*;q=0.8");
    m_reply = m_nam.get(req);
    connect(m_reply, &QNetworkReply::finished, this, &UpdateChecker::onAtomFinished);
}

void UpdateChecker::onAtomFinished() {
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply)
        return;
    m_reply = nullptr;
    QVariantMap info;
    if (reply->error() == QNetworkReply::NoError) {
        QXmlStreamReader xml(reply->readAll());
        QString tag, link, content;
        bool inEntry = false;
        bool gotEntry = false;
        while (!xml.atEnd()) {
            xml.readNext();
            if (xml.isStartElement()) {
                const QString name = xml.name().toString();
                if (name == QStringLiteral("entry")) {
                    if (gotEntry)
                        break;   // 只取最新一条
                    inEntry = true;
                } else if (inEntry && name == QStringLiteral("title")) {
                    tag = xml.readElementText().trimmed();
                } else if (inEntry && name == QStringLiteral("link")) {
                    const QString rel = xml.attributes().value(QStringLiteral("rel")).toString();
                    if (rel.isEmpty() || rel == QStringLiteral("alternate")) {
                        const QString href = xml.attributes().value(QStringLiteral("href")).toString();
                        if (!href.isEmpty())
                            link = href;
                    }
                } else if (inEntry && name == QStringLiteral("content")) {
                    content = xml.readElementText();
                }
            } else if (xml.isEndElement() && xml.name() == QStringLiteral("entry")) {
                gotEntry = true;
                inEntry = false;
            }
        }
        if (!tag.isEmpty()) {
            QString latest = tag;
            latest.remove(QRegularExpression(QStringLiteral("^[vV]")));
            info[QStringLiteral("latest")] = latest;
            info[QStringLiteral("tag")] = tag;
            if (link.isEmpty())
                link = QStringLiteral("https://github.com/%1/releases/tag/%2")
                           .arg(sjj::GITHUB_REPO, tag);
            info[QStringLiteral("html_url")] = link;
            info[QStringLiteral("name")] = tag;
            info[QStringLiteral("body")] = QTextDocumentFragment::fromHtml(content).toPlainText();
            // 发布附件名固定为 SuperCOM.exe，可直接按 tag 拼接下载地址
            info[QStringLiteral("exe_url")] =
                QStringLiteral("https://github.com/%1/releases/download/%2/SuperCOM.exe")
                    .arg(sjj::GITHUB_REPO, tag);
        } else {
            m_lastError += QStringLiteral(" / Releases 源未找到版本信息");
        }
    } else {
        const int httpStatus =
            reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QString atomErr = reply->errorString();
        if (httpStatus > 0)
            atomErr += QStringLiteral(" (HTTP %1)").arg(httpStatus);
        m_lastError += QStringLiteral(" / Releases 源: ") + atomErr;
    }
    reply->deleteLater();
    if (!info.isEmpty()
        && bodyHasOnlyChangelogPlaceholder(info.value(QStringLiteral("body")).toString())) {
        requestCompareFallback(info);
        return;
    }
    emit resultReady(info, m_manual);
}

// ================= ExeDownloader =================

ExeDownloader::ExeDownloader(const QString& url, int threads, QObject* parent)
    : QThread(parent), m_url(url), m_threads(threads > 0 ? threads : 1) {}

ExeDownloader::~ExeDownloader() {
    if (isRunning()) {
        m_cancel = true;
        wait(3000);
    }
}

void ExeDownloader::cancel() {
    m_cancel = true;
}

// 探测服务器是否支持 Range；支持返回 Content-Length，否则 -1
qint64 ExeDownloader::checkRangeSupport() {
    QNetworkAccessManager nam;
    QNetworkRequest req{QUrl(m_url)};
    req.setRawHeader("User-Agent", QStringLiteral("SuperCOM/%1").arg(APP_VERSION).toUtf8());
    req.setRawHeader("Range", "bytes=0-0");
    QNetworkReply* reply = nam.get(req);
    QEventLoop loop;
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();
    const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if (status != 206) {
        reply->deleteLater();
        return -1;
    }
    // Content-Range: bytes 0-0/123456 → 取总大小
    const QByteArray cr = reply->rawHeader("Content-Range");
    reply->deleteLater();
    const int slash = cr.lastIndexOf('/');
    if (slash >= 0 && slash + 1 < cr.size())
        return cr.mid(slash + 1).toLongLong();
    return -1;
}

// 单线程下载（Range 不支持 / threads<=1 回退）
void ExeDownloader::downloadSingle(const QString& tmp, qint64 total) {
    QNetworkAccessManager nam;
    QNetworkRequest req{QUrl(m_url)};
    req.setRawHeader("User-Agent", QStringLiteral("SuperCOM/%1").arg(APP_VERSION).toUtf8());
    QNetworkReply* reply = nam.get(req);
    QFile f(tmp);
    if (!f.open(QIODevice::WriteOnly))
        throw QStringLiteral("无法创建文件: ") + tmp;
    qint64 done = 0;
    QElapsedTimer timer;
    timer.start();
    QEventLoop loop;
    connect(reply, &QNetworkReply::readyRead, &loop, [&] {
        if (m_cancel) {
            reply->abort();
            return;
        }
        const QByteArray chunk = reply->readAll();
        f.write(chunk);
        done += chunk.size();
        const qint64 elapsed = qMax<qint64>(1, timer.elapsed());
        emit progress(done, total, qMax<qint64>(0, done * 1000 / elapsed / 1024));
    });
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();
    f.close();
    if (reply->error() != QNetworkReply::NoError && !m_cancel)
        throw reply->errorString();
    if (m_cancel)
        throw QStringLiteral("下载已取消");
    reply->deleteLater();
}

// 多线程 Range 分块下载
namespace {

class ChunkWorker : public QRunnable {
public:
    ChunkWorker(const QString& url, qint64 start, qint64 end, const QString& tmp,
                QAtomicInteger<qint64>* done, QAtomicInteger<bool>* cancel,
                QString* firstError, QMutex* errMutex)
        : m_url(url), m_start(start), m_end(end), m_tmp(tmp),
          m_done(done), m_cancel(cancel), m_firstError(firstError), m_errMutex(errMutex) {}

    void run() override {
        QNetworkAccessManager nam;
        QNetworkRequest req{QUrl(m_url)};
        req.setRawHeader("User-Agent", QStringLiteral("SuperCOM/%1").arg(APP_VERSION).toUtf8());
        req.setRawHeader("Range", QStringLiteral("bytes=%1-%2").arg(m_start).arg(m_end).toUtf8());
        QNetworkReply* reply = nam.get(req);
        QFile f(m_tmp);
        if (!f.open(QIODevice::ReadWrite)) {
            setError(QStringLiteral("无法打开临时文件: ") + m_tmp);
            reply->deleteLater();
            return;
        }
        f.seek(m_start);
        QEventLoop loop;
        QObject::connect(reply, &QNetworkReply::readyRead, &loop, [&] {
            if (m_cancel->loadRelaxed()) {
                reply->abort();
                return;
            }
            const QByteArray chunk = reply->readAll();
            f.write(chunk);
            m_done->fetchAndAddRelaxed(qint64(chunk.size()));
        });
        QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
        loop.exec();
        f.close();
        if (reply->error() != QNetworkReply::NoError && !m_cancel->loadRelaxed())
            setError(reply->errorString());
        reply->deleteLater();
    }

private:
    void setError(const QString& msg) {
        QMutexLocker locker(m_errMutex);
        if (m_firstError->isEmpty())
            *m_firstError = msg;
    }

    QString m_url;
    qint64 m_start = 0;
    qint64 m_end = 0;
    QString m_tmp;
    QAtomicInteger<qint64>* m_done = nullptr;
    QAtomicInteger<bool>* m_cancel = nullptr;
    QString* m_firstError = nullptr;
    QMutex* m_errMutex = nullptr;
};

} // namespace

void ExeDownloader::downloadMulti(const QString& tmp, qint64 total) {
    const int n = int(qMax<qint64>(1, qMin<qint64>(m_threads, total / (256 * 1024) + 1)));
    const qint64 chunk = total / n;
    // 预分配文件（r+b 按偏移写入）
    {
        QFile f(tmp);
        if (!f.open(QIODevice::WriteOnly))
            throw QStringLiteral("无法创建文件: ") + tmp;
        f.resize(total);
    }
    QAtomicInteger<qint64> done{0};
    QAtomicInteger<bool> cancelFlag{false};
    QString firstError;
    QMutex errMutex;
    QThreadPool pool;
    pool.setMaxThreadCount(n);
    for (int i = 0; i < n; ++i) {
        const qint64 start = i * chunk;
        const qint64 end = (i == n - 1) ? total - 1 : (i + 1) * chunk - 1;
        pool.start(new ChunkWorker(m_url, start, end, tmp, &done, &cancelFlag,
                                   &firstError, &errMutex));
    }
    QElapsedTimer timer;
    timer.start();
    // 等待所有分块完成（期间汇总进度；取消时置 cancelFlag 让分块线程退出）
    while (!pool.waitForDone(50)) {
        if (m_cancel) {
            cancelFlag = true;
            break;
        }
        const qint64 elapsed = qMax<qint64>(1, timer.elapsed());
        const qint64 d = done.loadRelaxed();
        emit progress(d, total, qMax<qint64>(0, d * 1000 / elapsed / 1024));
    }
    pool.waitForDone(100);
    if (m_cancel)
        throw QStringLiteral("下载已取消");
    if (!firstError.isEmpty())
        throw firstError;
    emit progress(done.loadRelaxed(), total, 0);
}

void ExeDownloader::run() {
    const QString tmp = QCoreApplication::applicationDirPath()
        + QStringLiteral("/SuperCOM.update.exe");
    try {
        const qint64 total = checkRangeSupport();
        if (total > 0 && m_threads > 1 && total > 2 * 1024 * 1024) {
            // 服务器支持 Range 且文件 > 2MB 才多线程（小文件单线程更快）
            downloadMulti(tmp, total);
        } else {
            downloadSingle(tmp, total);
        }
        if (QFileInfo(tmp).size() == 0)
            throw QStringLiteral("下载文件为空");
        emit finishedOk(tmp);
    } catch (const QString& e) {
        if (m_cancel)
            emit failed(QStringLiteral("下载已取消"));
        else
            emit failed(e);
        QFile::remove(tmp);   // 清理半成品临时文件
    } catch (...) {
        emit failed(QStringLiteral("未知错误"));
        QFile::remove(tmp);
    }
}
