# SuperCOM（C++ / Qt6 版）

Windows 串口调试工具，功能与原 PySide6 版（`../sjj_com_tool.py`）完全一致：
模仿 SSCOM 软件功能，增加接收区滚动暂停、字符编码切换、搜索、筛选功能。

## 环境依赖（仅静态链接）

| 项目 | 要求 |
|------|------|
| Qt | **Qt 6.8.2 静态库（MinGW x64）**：使用仓库内置 `prebuilt/qt-static-6.8.2-win64.zip`，无需另装 Qt |
| 编译器 | MinGW-w64 GCC 14.1（w64devkit v1.23.0） |
| 构建工具 | CMake 3.16+、Ninja |
| 操作系统 | Windows 10/11（DWM 阴影/圆角仅 Windows 生效） |

> 工程**只支持静态链接 Qt**，已移除动态库构建/部署配置；若检测到动态 Qt，CMake 会直接报错。
> 静态包已包含 Widgets、SerialPort、Network、Core5Compat 及其依赖。

## 构建（静态单文件）

一键脚本（推荐，本地与 CI 通用）：

```bat
cd cpp
build_static.bat
```

脚本流程：
1. 检查 MinGW 工具链（`W64DEVKIT`，默认仓库内 `toolchain/w64devkit`，也支持 `toolchain/cmake` 内置 CMake）与 ninja；
2. 若 `QT_STATIC_PREFIX`（默认仓库内 `qt-static`）下没有静态 Qt，则自动解压仓库自带的 `prebuilt\qt-static-6.8.2-win64.zip`；
3. 仅编译本项目 `src/` 源码并静态链接，输出 `dist_static\SuperCOM.exe`（strip 后约 17 MB）。

手动 CMake 流程（静态 Qt 前缀需先解压好）：

```bash
# 例：先解压 prebuilt/qt-static-6.8.2-win64.zip 到 cpp/qt-static
cmake -S . -B build_static -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH=<qt-static 解压目录> \
  -DCMAKE_CXX_COMPILER=<w64devkit>/bin/g++.exe -DCMAKE_MAKE_PROGRAM=<w64devkit>/bin/ninja.exe \
  -DAPP_VERSION=dev
cmake --build build_static
```

- 产物：`build_static/SuperCOM.exe`（strip 后输出到 `dist_static/SuperCOM.exe`）。
- 可通过 `-DAPP_VERSION=2.0.3` 注入版本号（GitHub Actions 打包使用）。
- 不再需要 `windeployqt` 或随附 Qt DLL，exe 只依赖 Windows 系统 DLL。
- 仓库内 `prebuilt/qt-static-6.8.2-win64.zip` 是用官方 Qt 6.8.2 源码按 `build_static.bat` 中配置编译的产物（未修改 Qt 源码）；仅升级 Qt 或调整编译参数时才需要重编并替换该包，同时把 workflow 中 `app-build-6.8.2-v3` 的版本号递增。

## 目录结构

```
cpp/
├── CMakeLists.txt        # CMake 构建脚本（AUTOMOC + 资源 + dwmapi）
├── resources.qrc         # 应用图标（内嵌 imgs/ic_xue_xi.png）
└── src/
    ├── main.cpp          # 入口：字号/图标/主窗口
    ├── serialtool.h/.cpp # 主窗口：全部业务逻辑（~1700 行）
    ├── themes.h/.cpp     # 主题系统：Catppuccin Mocha/Latte + 全局 QSS 生成
    ├── utils.h/.cpp      # 编码转换、HEX 解析/显示、8 种校验算法、版本比较、图标
    ├── combobox.h/.cpp   # 主题化下拉框（箭头覆盖）+ 端口下拉
    ├── themechkbox.h/.cpp# 主题化复选框（手动绘制对勾）
    ├── titlebar.h/.cpp   # 自绘标题栏（拖动/双击/右键/版本号点击检查更新）
    └── updater.h/.cpp    # GitHub Releases 检查 + HTTP Range 多线程分块下载
```

## 与原 Python 版功能对照

| Python 版（PySide6） | C++ 版（Qt6） |
|---|---|
| pyserial 读线程 | `QSerialPort` readyRead 信号（无需线程，更简洁） |
| HEX/文本双模式收发 | 一致（`hexBody` 保留 0x0A 分包换行逻辑） |
| 7 种接收编码 | 一致（GBK/GB2312 走 QTextCodec，UTF-16LE/BE/ASCII 手写） |
| 8 种校验算法 + 第[x]字节范围 | 一致（含 0-ADD8/ADD16/ModbusCRC16/CCITT/CRC32，CRLF 参与计算） |
| 暂停刷新 / 搜索高亮 / 筛选 | 一致（ExtraSelection 高亮、200ms 防抖） |
| 定时发送 / 文件发送（可停止） | 一致（4096 字节分块，QTimer::singleShot 驱动） |
| 历史记录 / 快捷命令 / 循环发送 | 一致（动态行 + 右键改名 + 循环轮询） |
| 双主题（Catppuccin） | 一致（QSS 模板与 Python 版逐条对应） |
| 无边框窗口 + DWM 阴影/圆角 | 一致（FramelessWindowHint + DwmExtendFrameIntoClientArea） |
| GitHub 更新检查 + 分块下载 | 一致（QNetworkAccessManager + QThreadPool Range 分块） |
| `<exe名>_config.json` 配置持久化 | 一致（文件名跟随 exe，字段名完全兼容，可直接复用旧配置） |
| 自动更新替换重启（bat） | 一致（UTF-8 BOM 脚本 + cmd 静默执行） |

## 说明

- 配置保存位置：与 Python 版相同，放在**可执行文件所在目录**，文件名实时跟随 exe 名
  （如 `SuperCOM.exe` → `SuperCOM_config.json`；取不到 exe 名时回退 `SuperCOM_config.json`），
  字段名与原版一致，可直接继承已保存的配置。

## 静态单文件构建说明（唯一构建方式）

`build_static.bat` 的环境变量覆盖项：`W64DEVKIT`（工具链目录，默认 `<repo>/toolchain/w64devkit`）、`QT_STATIC_PREFIX`（静态 Qt 解压/安装目录，默认 `<repo>/qt-static`）。

本地依赖目录（均已加入 `.gitignore`，不提交）：`qt-src/`（静态 Qt 源码与构建目录）、`qt-static/`（静态 Qt 安装/解压目录）、`toolchain/`（本地 MinGW/CMake）；仅 `prebuilt/` 预编译静态库包随仓库提交。

- 仓库自带 `prebuilt/qt-static-6.8.2-win64.zip`，脚本只负责解压并编译应用，不包含编译 Qt 源码的步骤。
- 产物 `dist_static/SuperCOM.exe`（strip 后约 17 MB）为**纯静态链接**：
  `objdump -p` 确认只依赖 Windows 系统 DLL（KERNEL32/USER32/GDI32/WS2_32/SETUPAPI 等），
  无任何 Qt / libgcc / libstdc++ / winpthread DLL，可单独拷贝到任意 Windows 10/11 运行。
- strip 使用工具链自带 `strip.exe`，无条件执行；不使用 UPX（UPX 加壳会触发 Defender 启发式误报）。
- 所有本地测试与 CI 测试均使用静态构建产物 `dist_static/SuperCOM.exe`（或 `build_static/SuperCOM.exe`），不再使用动态构建。
- 升级 Qt 版本或调整 Qt 编译参数时，需离线重编静态 Qt 并替换 `prebuilt/qt-static-6.8.2-win64.zip`（脚本不负责该步骤）。

> 注意：Qt 6.8 的样式插件为 ModernWindows 风格；
> 静态导入插件逻辑在 `main.cpp`（`SUPERCOM_STATIC_BUILD` 宏）与 `CMakeLists.txt` 中处理。
