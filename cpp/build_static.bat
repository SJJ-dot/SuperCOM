@echo off
setlocal

REM ============================================================
REM  SuperCOM - one-click static single-file build script
REM
REM  Uses the bundled prebuilt static Qt package
REM  (prebuilt\qt-static-6.8.2-win64.zip); no Qt source build needed.
REM
REM  What it does:
REM   1. Check MinGW toolchain (w64devkit) and ninja
REM   2. Extract prebuilt static Qt if not already installed
REM   3. Build the app statically -> zero-dependency single exe
REM   4. Copy to dist_static\SuperCOM.exe and strip
REM
REM  Overridable config (environment variables):
REM    W64DEVKIT          MinGW toolchain dir
REM                       (default: <repo>\toolchain\w64devkit)
REM    QT_STATIC_PREFIX   Static Qt install/extract dir
REM                       (default: <repo>\qt-static)
REM ============================================================

set "QT_VERSION=6.8.2"
set "APP_DIR=%~dp0"

REM ---------- paths (repo-local defaults) ----------
if "%W64DEVKIT%"=="" set "W64DEVKIT=%APP_DIR%..\toolchain\w64devkit"
if "%QT_STATIC_PREFIX%"=="" set "QT_STATIC_PREFIX=%APP_DIR%..\qt-static"

set "TOOLCHAIN_BIN=%W64DEVKIT%\bin"

echo.
echo ==== SuperCOM static build ====
echo.

REM ---------- [1/4] toolchain check ----------
echo [1/4] Checking MinGW toolchain...
if not exist "%TOOLCHAIN_BIN%\gcc.exe" (
    echo   [ERROR] Toolchain not found: %TOOLCHAIN_BIN%
    echo   Please download w64devkit v1.23.0 and extract to %W64DEVKIT%:
    echo   https://github.com/skeeto/w64devkit/releases/download/v1.23.0/w64devkit-1.23.0.zip
    exit /b 1
)
set "PATH=%TOOLCHAIN_BIN%;%PATH%"
REM 仓库内置 CMake（toolchain\cmake\bin）优先，CI 等环境可继续使用系统 cmake
if exist "%APP_DIR%..\toolchain\cmake\bin\cmake.exe" set "PATH=%APP_DIR%..\toolchain\cmake\bin;%PATH%"
set "CC=%TOOLCHAIN_BIN%\gcc.exe"
set "CXX=%TOOLCHAIN_BIN%\g++.exe"
"%TOOLCHAIN_BIN%\gcc.exe" --version 2>nul | findstr /b "gcc"

REM ---------- ninja detection ----------
REM w64devkit v1.23.0 does NOT ship ninja; fall back to a ninja on PATH
REM (e.g. GitHub Actions runner provides one).
set "NINJA="
if exist "%TOOLCHAIN_BIN%\ninja.exe" set "NINJA=%TOOLCHAIN_BIN%\ninja.exe"
if not defined NINJA for /f "delims=" %%i in ('where ninja 2^>nul') do if not defined NINJA set "NINJA=%%i"
if not defined NINJA (
    echo   [ERROR] ninja not found. Install ninja or w64devkit v2.9.0+, or put ninja.exe on PATH.
    exit /b 1
)
echo   [OK] ninja: %NINJA%

REM ---------- [2/4] static Qt (prebuilt package) ----------
echo.
echo [2/4] Preparing static Qt...
set "QT_CORE=%QT_STATIC_PREFIX%\lib\libQt6Core.a"
set "PREBUILT_QT_ZIP=%APP_DIR%..\prebuilt\qt-static-%QT_VERSION%-win64.zip"

if not exist "%QT_CORE%" (
    if not exist "%PREBUILT_QT_ZIP%" (
        echo   [ERROR] Prebuilt static Qt package missing: %PREBUILT_QT_ZIP%
        exit /b 1
    )
    echo   [INFO] Extracting bundled prebuilt static Qt to %QT_STATIC_PREFIX% ...
    powershell -NoProfile -ExecutionPolicy Bypass -Command "New-Item -ItemType Directory -Force -Path $env:QT_STATIC_PREFIX | Out-Null; Expand-Archive -LiteralPath $env:PREBUILT_QT_ZIP -DestinationPath $env:QT_STATIC_PREFIX -Force"
    if errorlevel 1 (
        echo   [ERROR] failed to extract prebuilt static Qt
        exit /b 1
    )
)

for %%L in (libQt6Core.a libQt6Gui.a libQt6Widgets.a libQt6Network.a libQt6SerialPort.a libQt6Core5Compat.a) do (
    if not exist "%QT_STATIC_PREFIX%\lib\%%L" (
        echo   [ERROR] missing static Qt lib: %QT_STATIC_PREFIX%\lib\%%L
        exit /b 1
    )
)
echo   [OK] Static Qt ready: %QT_STATIC_PREFIX%

REM ---------- [3/4] build app ----------
echo.
echo [3/4] Building app (static)...
if "%APP_VERSION%"=="" set "APP_VERSION=dev"
echo   [INFO] APP_VERSION=%APP_VERSION%
pushd "%APP_DIR%"
cmake -S . -B build_static -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="%QT_STATIC_PREFIX%" -DCMAKE_CXX_COMPILER="%TOOLCHAIN_BIN%\g++.exe" -DCMAKE_MAKE_PROGRAM="%NINJA%" -DAPP_VERSION="%APP_VERSION%"
if errorlevel 1 (
    popd
    echo   [ERROR] app configure failed; try deleting cpp\build_static and rerun
    exit /b 1
)
cmake --build build_static
if errorlevel 1 (
    popd
    echo   [ERROR] app build failed
    exit /b 1
)
popd

REM ---------- [4/4] output: single exe (no UPX) + strip ----------
REM 说明: UPX 加壳会触发 Microsoft Defender 启发式误报 (Wacatac/PUA 规则)，
REM       实测会被 Defender 直接报毒删除，故不再启用 UPX，仅产出 strip 版。
echo.
echo [4/4] Copying and shrinking exe (strip)...
if not exist "%APP_DIR%dist_static" mkdir "%APP_DIR%dist_static"
copy /y "%APP_DIR%build_static\SuperCOM.exe" "%APP_DIR%dist_static\SuperCOM.exe" >nul
if errorlevel 1 (
    echo   [ERROR] copy to dist_static failed
    exit /b 1
)
"%TOOLCHAIN_BIN%\strip.exe" -s "%APP_DIR%dist_static\SuperCOM.exe"
if errorlevel 1 echo   [WARN] strip failed, skipping (exe stays unstripped)

echo.
echo ============================================================
echo  BUILD OK!
echo  Single-file exe: %APP_DIR%dist_static\SuperCOM.exe
for %%A in ("%APP_DIR%dist_static\SuperCOM.exe") do echo  Size: %%~zA bytes
echo  (zero-dependency, runs on any 64-bit Win10/11)
echo ============================================================
endlocal
exit /b 0
