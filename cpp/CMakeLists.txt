# SuperCOM (C++ / Qt6) 串口调试工具
# 功能与原 PySide6 版完全一致。
# 依赖：Qt 6.5+（Widgets / SerialPort / Network / Core5Compat 组件）
cmake_minimum_required(VERSION 3.16)

project(SuperCOM VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ===== 体积优化（替代已废弃的 UPX 加壳） =====
# UPX 加壳会触发 Microsoft Defender 误报(Wacatac/PUA)，已移除。
# 改用编译期优化压缩体积，安全无副作用、不影响杀软判定：
#   -Os                优化尺寸（代码更小）
#   -ffunction-sections/-fdata-sections + --gc-sections
#                      把每个函数/数据放独立 section，链接时剔除未用部分
#                      （对静态 Qt 收益最大：只链接真正用到的 Qt 代码）
# 注：不用 -flto —— w64devkit 精简版 GCC 未启用 LTO 支持，会报错。
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS_RELEASE
        "${CMAKE_CXX_FLAGS_RELEASE} -Os -ffunction-sections -fdata-sections")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE
        "${CMAKE_EXE_LINKER_FLAGS_RELEASE} -Wl,--gc-sections")
endif()

# MSVC 使用 UTF-8 源码字符集（源码含中文注释/字符串）
if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 REQUIRED COMPONENTS Widgets SerialPort Network Core5Compat)

add_executable(SuperCOM
    resources.qrc
    src/main.cpp
    src/themes.h
    src/themes.cpp
    src/utils.h
    src/utils.cpp
    src/combobox.h
    src/combobox.cpp
    src/listpopup.h
    src/listpopup.cpp
    src/themechkbox.h
    src/themechkbox.cpp
    src/titlebar.h
    src/titlebar.cpp
    src/oscilloscope.h
    src/oscilloscope.cpp
    src/updater.h
    src/updater.cpp
    src/selfupdate.h
    src/selfupdate.cpp
    src/serialtool.h
    src/serialtool.cpp
)

target_link_libraries(SuperCOM PRIVATE
    Qt6::Widgets
    Qt6::SerialPort
    Qt6::Network
    Qt6::Core5Compat
)

# ===== 仅支持全静态链接（已移除动态库构建配置） =====
# 静态 Qt 使用仓库内置预编译包 prebuilt/qt-static-6.8.2-win64.zip
# （build_static.bat 会自动解压到 QT_STATIC_PREFIX；也可手动解压后传 CMAKE_PREFIX_PATH）
get_target_property(_qt_core_type Qt6::Core TYPE)
if(NOT _qt_core_type STREQUAL "STATIC_LIBRARY")
    message(FATAL_ERROR
        "SuperCOM 仅支持静态链接 Qt，检测到的 Qt6::Core 类型为 '${_qt_core_type}'。\n"
        "请使用仓库内置静态 Qt：运行 cpp/build_static.bat（自动解压 prebuilt/qt-static-6.8.2-win64.zip），\n"
        "或手动解压该包后将 -DCMAKE_PREFIX_PATH 指向解压目录。")
endif()
target_compile_definitions(SuperCOM PRIVATE SUPERCOM_STATIC_BUILD)
target_link_libraries(SuperCOM PRIVATE
    Qt6::QWindowsIntegrationPlugin
    Qt6::QModernWindowsStylePlugin
)
# 全静态链接：libgcc/libstdc++/winpthread 均静态，exe 只依赖系统 DLL
target_link_options(SuperCOM PRIVATE -static -static-libgcc -static-libstdc++)

# 版本号注入（可被 CI 覆盖，例如：-DAPP_VERSION=2.0.3）
if(NOT DEFINED APP_VERSION)
    set(APP_VERSION "dev")
endif()
target_compile_definitions(SuperCOM PRIVATE APP_VERSION="${APP_VERSION}")

# Windows 版本资源（右键 exe 属性→详细信息可见文件版本/产品版本）
# 从 APP_VERSION 拆出 主.次.修订，生成 VERSIONINFO 资源
if(WIN32)
    # 从 APP_VERSION 提取纯数字版本（"dev"/"v2.0.1"/"2.0.3" 均可，缺失段补 0）
    string(REGEX MATCHALL "[0-9]+" _ver_nums "${APP_VERSION}")
    list(LENGTH _ver_nums _ver_len)
    set(APP_VERSION_MAJOR 0)
    set(APP_VERSION_MINOR 0)
    set(APP_VERSION_PATCH 0)
    if(_ver_len GREATER 0)
        list(GET _ver_nums 0 APP_VERSION_MAJOR)
    endif()
    if(_ver_len GREATER 1)
        list(GET _ver_nums 1 APP_VERSION_MINOR)
    endif()
    if(_ver_len GREATER 2)
        list(GET _ver_nums 2 APP_VERSION_PATCH)
    endif()
    configure_file(src/app.rc.in ${CMAKE_CURRENT_BINARY_DIR}/app.rc @ONLY)
    # 将应用图标复制到构建目录，与生成的 app.rc 同级，供资源编译器嵌入 ICON 资源
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../imgs/ic_xue_xi.ico
                   ${CMAKE_CURRENT_BINARY_DIR}/app_icon.ico COPYONLY)
    target_sources(SuperCOM PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/app.rc)
endif()

if(WIN32)
    # Qt6::Core 会根据 WIN32_EXECUTABLE 属性自动链接 Qt6::EntryPointPrivate
    # shell32：自更新时用 ShellExecuteEx("runas") 提权重跑
    target_link_libraries(SuperCOM PRIVATE dwmapi shell32)
    set_target_properties(SuperCOM PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
