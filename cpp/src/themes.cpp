#include "themes.h"

namespace sjj {

ThemeColors themeDark() {
    ThemeColors t;
    t["name"]            = QStringLiteral("深色");
    t["win_bg"]          = QStringLiteral("#1E1E2E");       // 主窗口背景（paintEvent 绘制）
    t["titlebar_bg"]     = QStringLiteral("#181825");       // 标题栏背景
    t["titlebar_fg"]     = QStringLiteral("#CDD6F4");       // 标题栏文字/按钮
    t["titlebar_hover"]  = QStringLiteral("rgba(49,50,68,200)");
    t["titlebar_border"] = QStringLiteral("rgba(49,50,68,200)");
    t["close_hover"]     = QStringLiteral("#D20F39");       // 关闭按钮悬停
    t["panel_bg"]        = QStringLiteral("#24273A");       // GroupBox 背景
    t["panel_border"]    = QStringLiteral("rgba(49,50,68,180)");
    t["edit_bg"]         = QStringLiteral("#181825");       // 接收/发送区背景
    t["edit_send_bg"]    = QStringLiteral("#181825");       // 发送框专用背景（与 edit_bg 同）
    t["edit_fg"]         = QStringLiteral("#CDD6F4");
    t["recv_text"]       = QStringLiteral("#179299");   // 接收内容（青蓝，与「发送文件」按钮同色）
    t["edit_sel"]        = QStringLiteral("rgba(69,71,90,200)");
    t["tab_pane"]        = QStringLiteral("#1E1E2E");
    t["tab_sel_bg"]      = QStringLiteral("#313244");
    t["tab_sel_fg"]      = QStringLiteral("#CDD6F4");
    t["tab_uns_fg"]      = QStringLiteral("#6C7086");
    t["tab_hover"]       = QStringLiteral("rgba(49,50,68,120)");
    t["status_bg"]       = QStringLiteral("#11111B");
    t["status_fg"]       = QStringLiteral("#9399B2");
    t["status_border"]   = QStringLiteral("rgba(49,50,68,200)");
    t["text_primary"]    = QStringLiteral("#CDD6F4");
    t["text_secondary"]  = QStringLiteral("#7F849C");
    t["btn_bg"]          = QStringLiteral("#313244");
    t["btn_hover"]       = QStringLiteral("#45475A");
    t["btn_fg"]          = QStringLiteral("#CDD6F4");
    t["input_bg"]        = QStringLiteral("#181825");
    t["input_border"]    = QStringLiteral("#45475A");
    t["popup_bg"]        = QStringLiteral("#1E1E2E");   // 弹窗卡片底板（与深色窗口底色 win_bg 一致）
    t["combo_item_bg"]   = QStringLiteral("#24273A");   // 弹窗条目卡片背景（比底板略亮的表面色，形成层次）
    t["combo_item_sel"]  = QStringLiteral("#585B70");   // 深色下拉选中背景：surface2（#24273A 对比太弱不可见，#313244 也弱；#585B70 明显但不刺眼）
    t["list_bg"]         = QStringLiteral("#181825");
    t["list_sel"]        = QStringLiteral("#313244");
    t["row_alt_bg"]      = QStringLiteral("#2A2C3A");   // 列表奇偶行交替背景（深色主题，柔和 surface）
    t["row0_bg"]         = QStringLiteral("#40A02B");   // 奇偶行交替色 0（绿）
    t["row1_bg"]         = QStringLiteral("#C77D14");   // 奇偶行交替色 1（橙）
    t["menu_bg"]         = QStringLiteral("#1E1E2E");
    t["menu_sel"]        = QStringLiteral("#313244");
    t["menu_fg"]         = QStringLiteral("#CDD6F4");
    t["scrollbar_handle"]= QStringLiteral("#45475A");
    t["scrollbar_hover"] = QStringLiteral("#585B70");
    t["ok_color"]        = QStringLiteral("#A6E3A1");
    t["err_color"]       = QStringLiteral("#F38BA8");
    t["cs_border"]       = QStringLiteral("#FAB387");       // 校验高亮边框（橙）
    t["cs_bg"]           = QStringLiteral("rgba(250,179,135,45)");
    t["link_color"]      = QStringLiteral("#89B4FA");
    t["accent"]          = QStringLiteral("#89B4FA");
    t["accent_fg"]       = QStringLiteral("#1E1E2E");   // 强调色上的文字（深色主题：强调色偏亮，用深字）
    t["progress_bg"]     = QStringLiteral("#24273A");   // 进度条未填充背景（深色主题）
    t["progress_chunk"]  = QStringLiteral("#1E66F5");   // 进度条填充（深色主题：深蓝，配白字）
    t["progress_text"]   = QStringLiteral("#FFFFFF");   // 进度条文字（深色主题：白字）
    return t;
}

ThemeColors themeLight() {
    ThemeColors t;
    t["name"]            = QStringLiteral("浅色");
    t["win_bg"]          = QStringLiteral("#EFF1F5");
    t["titlebar_bg"]     = QStringLiteral("#E6E9EF");
    t["titlebar_fg"]     = QStringLiteral("#4C4F69");
    t["titlebar_hover"]  = QStringLiteral("rgba(204,208,218,120)");
    t["titlebar_border"] = QStringLiteral("rgba(204,208,218,180)");
    t["close_hover"]     = QStringLiteral("#D20F39");
    t["panel_bg"]        = QStringLiteral("#FFFFFF");
    t["panel_border"]    = QStringLiteral("rgba(204,208,218,180)");
    t["edit_bg"]         = QStringLiteral("#FFFFFF");
    t["edit_send_bg"]    = QStringLiteral("#EFF1F5");       // 发送框专用背景（浅色主题）
    t["edit_fg"]         = QStringLiteral("#4C4F69");
    t["recv_text"]       = QStringLiteral("#179299");   // 接收内容（青蓝，与「发送文件」按钮同色）
    t["edit_sel"]        = QStringLiteral("rgba(188,192,204,180)");
    t["tab_pane"]        = QStringLiteral("#EFF1F5");
    t["tab_sel_bg"]      = QStringLiteral("#FFFFFF");
    t["tab_sel_fg"]      = QStringLiteral("#4C4F69");
    t["tab_uns_fg"]      = QStringLiteral("#7C7F93");
    t["tab_hover"]       = QStringLiteral("rgba(204,208,218,120)");
    t["status_bg"]       = QStringLiteral("#DCE0E8");
    t["status_fg"]       = QStringLiteral("#5C5F77");
    t["status_border"]   = QStringLiteral("rgba(204,208,218,180)");
    t["text_primary"]    = QStringLiteral("#4C4F69");
    t["text_secondary"]  = QStringLiteral("#7C7F93");
    t["btn_bg"]          = QStringLiteral("#FFFFFF");
    t["btn_hover"]       = QStringLiteral("#EFF1F5");
    t["btn_fg"]          = QStringLiteral("#4C4F69");
    t["input_bg"]        = QStringLiteral("#FFFFFF");
    t["input_border"]    = QStringLiteral("#CCD0DA");
    t["popup_bg"]        = QStringLiteral("#EFF1F5");   // 弹窗卡片底板（与浅色窗口底色 win_bg 一致）
    t["combo_item_bg"]   = QStringLiteral("#FFFFFF");   // 弹窗条目卡片背景（白色）
    t["combo_item_sel"]  = QStringLiteral("#EFF1F5");   // 浅色下拉选中背景（用户指定，与 win_bg 一致）
    t["list_bg"]         = QStringLiteral("#FFFFFF");
    t["list_sel"]        = QStringLiteral("#E6E9EF");
    t["row_alt_bg"]      = QStringLiteral("#E9EFFB");   // 列表奇偶行交替背景（浅色主题，柔和淡蓝）
    t["row0_bg"]         = QStringLiteral("#40A02B");   // 奇偶行交替色 0（绿）
    t["row1_bg"]         = QStringLiteral("#C77D14");   // 奇偶行交替色 1（橙）
    t["menu_bg"]         = QStringLiteral("#FFFFFF");
    t["menu_sel"]        = QStringLiteral("#E6E9EF");
    t["menu_fg"]         = QStringLiteral("#4C4F69");
    t["scrollbar_handle"]= QStringLiteral("#CCD0DA");
    t["scrollbar_hover"] = QStringLiteral("#BCC0CC");
    t["ok_color"]        = QStringLiteral("#40A02B");
    t["err_color"]       = QStringLiteral("#D20F39");
    t["cs_border"]       = QStringLiteral("#FE640B");
    t["cs_bg"]           = QStringLiteral("#FFF3E0");
    t["link_color"]      = QStringLiteral("#1E66F5");
    t["accent"]          = QStringLiteral("#1E66F5");
    t["accent_fg"]       = QStringLiteral("#FFFFFF");   // 强调色上的文字（浅色主题：强调色偏深，用白字）
    t["progress_bg"]     = QStringLiteral("#DCE0E8");   // 进度条未填充背景（浅色主题：浅灰）
    t["progress_chunk"]  = QStringLiteral("#89B4FA");   // 进度条填充（浅色主题：浅蓝，配深字）
    t["progress_text"]   = QStringLiteral("#4C4F69");   // 进度条文字（浅色主题：深灰字）
    return t;
}

const ThemeColors& theme(const QString& name) {
    static const ThemeColors dark = themeDark();
    static const ThemeColors light = themeLight();
    return (name == QStringLiteral("dark")) ? dark : light;
}

// 全局 QSS 模板（占位符 {key} 由 buildQss 替换为主题色值）
static const char* QSS_TEMPLATE = R"(
#titleBar{background-color:{titlebar_bg};border-bottom:1px solid {titlebar_border};}
#titleBar QLabel{color:{titlebar_fg};background:transparent;}
#titleBar QToolButton{background:transparent;border:none;color:{titlebar_fg};padding:0;font-size:14px;font-family:Consolas;}
#titleBar QToolButton:hover{background:{titlebar_hover};}
#titleBar QToolButton#btn_close:hover{background:{close_hover};color:white;}
QWidget{background-color:{win_bg};color:{text_primary};}
QLabel{background:transparent;color:{text_primary};}
QGroupBox{background-color:{panel_bg};border:1px solid {panel_border};border-radius:8px;}
QPushButton{background-color:{btn_bg};color:{btn_fg};border:1px solid {input_border};border-radius:5px;padding:3px 6px;}
QPushButton:hover{background-color:{btn_hover};}
QPushButton:pressed{background-color:{panel_border};}
QPushButton:disabled{color:{text_secondary};}
/* 示波器左键功能：三选一，勾选态用强调色区分 */
QPushButton#oscMode{background-color:{btn_bg};color:{btn_fg};border:1px solid {input_border};border-radius:5px;padding:3px 8px;}
QPushButton#oscMode:hover{background-color:{btn_hover};}
QPushButton#oscMode:checked{background-color:{accent};color:{accent_fg};border-color:{accent};}
/* 强调按钮：按功能区分颜色（Catppuccin 调色板，深浅主题均清晰） */
QPushButton#btnConnect{background-color:#40A02B;color:#FFFFFF;border-color:#40A02B;}
QPushButton#btnConnect:hover{background-color:#36821F;}
QPushButton#btnDisconnect{background-color:#D20F39;color:#FFFFFF;border-color:#D20F39;}
QPushButton#btnDisconnect:hover{background-color:#B30F30;}
QPushButton#btnSend{background-color:#1E66F5;color:#FFFFFF;border-color:#1E66F5;}
QPushButton#btnSend:hover{background-color:#1A5AD4;}
QPushButton#btnClearSend{background-color:#FE640B;color:#FFFFFF;border-color:#FE640B;}
QPushButton#btnClearSend:hover{background-color:#E05900;}
QPushButton#btnPrimary{background-color:#1E66F5;color:#FFFFFF;border-color:#1E66F5;}
QPushButton#btnPrimary:hover{background-color:#1A5AD4;}
/* 间隔条纹色按钮组（相邻按钮用不同色，避免单调疲劳） */
QPushButton#btnClearRecv{background-color:#DF8E1D;color:#FFFFFF;border-color:#DF8E1D;}
QPushButton#btnClearRecv:hover{background-color:#C77D14;}
QPushButton#btnSendFile{background-color:#179299;color:#FFFFFF;border-color:#179299;}
QPushButton#btnSendFile:hover{background-color:#128086;}
QPushButton#btnStopSend{background-color:#D20F39;color:#FFFFFF;border-color:#D20F39;}
QPushButton#btnStopSend:hover{background-color:#B30F30;}
QPushButton#btnQuickCmd{background-color:#8839EF;color:#FFFFFF;border-color:#8839EF;}
QPushButton#btnQuickCmd:hover{background-color:#7A2FD6;}
QPushButton#btnHistory{background-color:#209FB5;color:#FFFFFF;border-color:#209FB5;}
QPushButton#btnHistory:hover{background-color:#1B8799;}
QLineEdit{background-color:{input_bg};color:{text_primary};border:1px solid {input_border};border-radius:5px;padding:2px 6px;}
QLineEdit:focus{border-color:{accent};}
/* 下拉框：外观与输入框统一（箭头由 StyledComboBox 自绘，故关闭原生箭头）。
   弹出列表不再用 Qt 原生弹层，改由自绘的 ListPopup 呈现（与快捷命令浮层同一套），
   故这里不再需要 QComboBox QAbstractItemView 相关规则。 */
QComboBox{background-color:{input_bg};color:{text_primary};border:1px solid {input_border};border-radius:5px;padding:1px 4px 1px 7px;min-height:20px;}
QComboBox:hover{border-color:{panel_border};}
QComboBox:on, QComboBox:focus, QComboBox[popupOpen="true"]{border-color:{accent};}
QComboBox:disabled{color:{text_secondary};border-color:{panel_border};}
QComboBox::drop-down{subcontrol-origin:padding;subcontrol-position:center right;width:20px;border:none;background:transparent;}
QComboBox::down-arrow{image:none;width:0;height:0;}
/* 菜单（右键菜单 / 快捷命令分组下拉）：与下拉弹出列表统一 */
QMenu{background-color:{menu_bg};color:{menu_fg};border:1px solid {input_border};padding:4px;}
QMenu::item{background:transparent;padding:5px 18px 5px 26px;border-radius:4px;margin:1px 2px;}
QMenu::item:selected{background-color:{accent};color:{accent_fg};}
QMenu::item:disabled{color:{text_secondary};}
QMenu::separator{height:1px;background:{panel_border};margin:4px 8px;}
QTextEdit{background-color:{edit_bg};color:{edit_fg};selection-background-color:{edit_sel};border:none;}
QTextEdit#txt_send{background-color:{edit_send_bg};border:1px solid {input_border};border-radius:5px;padding:3px 6px;}
QProgressBar{background-color:{progress_bg};border:1px solid {input_border};border-radius:3px;text-align:center;color:{progress_text};}
QProgressBar::chunk{background-color:{progress_chunk};border-radius:2px;margin:1px;}
QTabWidget::pane{background-color:{tab_pane};border:1px solid {panel_border};border-radius:6px;top:-1px;}
QTabBar::tab{background:transparent;padding:5px 12px;color:{tab_sel_fg};}
QTabBar::tab:selected{background:{tab_sel_bg};border:1px solid {panel_border};border-bottom:none;border-top-left-radius:6px;border-top-right-radius:6px;}
QTabBar::tab:!selected{background:transparent;color:{tab_uns_fg};}
QTabBar::tab:hover:!selected{background:{tab_hover};}
QListWidget{background-color:{list_bg};color:{text_primary};border:1px solid {input_border};border-radius:5px;}
QListWidget::item{padding:2px 6px;}
QListWidget::item:selected{background-color:{list_sel};color:{text_primary};}
QScrollArea{border:none;background:transparent;}
QScrollArea > QWidget > QWidget{background:transparent;}
QScrollBar:vertical{background:transparent;width:10px;margin:0;}
QScrollBar::handle:vertical{background:{scrollbar_handle};border-radius:5px;min-height:24px;}
QScrollBar::handle:vertical:hover{background:{scrollbar_hover};}
QScrollBar:horizontal{background:transparent;height:10px;margin:0;}
QScrollBar::handle:horizontal{background:{scrollbar_handle};border-radius:5px;min-width:24px;}
QScrollBar::add-line, QScrollBar::sub-line{height:0;width:0;}
QScrollBar::add-page, QScrollBar::sub-page{background:transparent;}
QToolTip{background-color:{menu_bg};color:{menu_fg};border:1px solid {input_border};}
/* 搜索条图标化开关（VS Code 风格：扁平、亮起=主色高亮） */
QToolButton#searchOpt{background:transparent;color:{text_primary};border:1px solid transparent;border-radius:3px;padding:0;font-weight:bold;font-size:11px;}
QToolButton#searchOpt:hover{background:{btn_hover};border-color:{panel_border};color:{accent};}
QToolButton#searchOpt:checked{background:{accent};color:#FFFFFF;border-color:{accent};}
/* 搜索条工具按钮（▲/▼/✕） */
QToolButton#searchNav, QToolButton#searchClose{background:transparent;color:{text_primary};border:1px solid transparent;border-radius:3px;padding:0;font-size:10px;}
QToolButton#searchNav:hover, QToolButton#searchClose:hover{background:{btn_hover};color:{accent};}
/* 标签页右上角 + 按钮 */
QToolButton#tabCornerPlus{background:transparent;color:{accent};border:1px solid {accent};border-radius:11px;font-size:14px;font-weight:bold;padding:0;margin:0 2px;}
QToolButton#tabCornerPlus:hover{background:{accent};color:#FFFFFF;}

/* 选项卡右上角下拉箭头：小号图标按钮（默认浅底描边，悬停加深，展开时主色） */
QToolButton#tabDropdown{background:{btn_bg};color:{text_secondary};border:1px solid {panel_border};border-radius:5px;font-size:10px;padding:0;}
QToolButton#tabDropdown:hover{background:{btn_hover};color:{accent};border-color:{panel_border};}
QToolButton#tabDropdown:pressed{background:{btn_hover};color:{accent};}
QToolButton#tabDropdown:checked{background:{accent};color:#FFFFFF;border-color:{accent};}
#statusBar{background-color:{status_bg};color:{status_fg};border-top:1px solid {status_border};}
#statusBar QLabel{color:{status_fg};background:transparent;}
QFrame#cs_group{border:none;background:transparent;}
QFrame#cs_group[cs_highlight="true"]{border:1px solid {cs_border};border-radius:3px;background:{cs_bg};}
)";

QString buildQss(const ThemeColors& c) {
    QString s = QString::fromUtf8(QSS_TEMPLATE);
    for (auto it = c.cbegin(); it != c.cend(); ++it)
        s.replace(QLatin1Char('{') + it.key() + QLatin1Char('}'), it.value());
    return s;
}

} // namespace sjj
