@echo off
REM Physics Blackboard 自动安装脚本
REM 此脚本会自动检测并安装所需的依赖（Qt、CMake、MinGW）

setlocal EnableDelayedExpansion

echo ========================================
echo 物理教学黑板 - 自动安装脚本
echo ========================================
echo.

REM 设置安装目录
set "INSTALL_DIR=%USERPROFILE%\PhysicsBlackboard"
set "QT_VERSION=6.6.3"
set "CMAKE_VERSION=3.28.3"
set "MINGW_VERSION=13.2.0"

REM 创建安装目录
if not exist "%INSTALL_DIR%" (
    mkdir "%INSTALL_DIR%"
    echo [1/6] 创建安装目录: %INSTALL_DIR%
) else (
    echo [1/6] 使用现有安装目录: %INSTALL_DIR%
)
echo.

REM 检查并安装 CMake
echo [2/6] 检查 CMake...
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo 未找到 CMake，正在下载...
    
    REM 下载 CMake
    set "CMAKE_URL=https://github.com/Kitware/CMake/releases/download/v%CMAKE_VERSION%/cmake-%CMAKE_VERSION%-windows-x86_64.zip"
    set "CMAKE_ZIP=%INSTALL_DIR%\cmake.zip"
    
    echo 正在下载 CMake...
    powershell -Command "& {Invoke-WebRequest -Uri '!CMAKE_URL!' -OutFile '!CMAKE_ZIP!' -UseBasicParsing}"
    
    if exist "%CMAKE_ZIP%" (
        echo 正在解压 CMake...
        powershell -Command "& {Expand-Archive -Path '!CMAKE_ZIP!' -DestinationPath '%INSTALL_DIR%' -Force}"
        
        REM 设置 CMake 路径
        set "CMAKE_PATH=%INSTALL_DIR%\cmake-%CMAKE_VERSION%-windows-x86_64"
        set "PATH=%CMAKE_PATH%\bin;%PATH%"
        
        echo CMake 安装成功
        del "%CMAKE_ZIP%"
    ) else (
        echo [错误] CMake 下载失败
        pause
        exit /b 1
    )
) else (
    echo CMake 已安装
)
echo.

REM 检查并安装 Qt
echo [3/6] 检查 Qt...
if not exist "%INSTALL_DIR%\Qt" (
    echo 未找到 Qt，正在下载...
    
    REM 使用 aqt 工具安装 Qt（更可靠）
    echo 正在安装 aqt 工具...
    pip install aqtinstall
    
    if %errorlevel% neq 0 (
        echo [错误] aqtinstall 安装失败，请确保已安装 Python 和 pip
        pause
        exit /b 1
    )
    
    echo 正在下载 Qt %QT_VERSION%...
    aqt install-qt windows desktop %QT_VERSION% mingw_64 -O "%INSTALL_DIR%"
    
    if %errorlevel% neq 0 (
        echo [错误] Qt 下载失败
        pause
        exit /b 1
    )
    
    echo Qt 安装成功
) else (
    echo Qt 已安装
)
echo.

REM 设置 Qt 路径
set "QT_PATH=%INSTALL_DIR%\%QT_VERSION%\mingw_64"
set "PATH=%QT_PATH%\bin;%PATH%"

REM 检查并安装 MinGW
echo [4/6] 检查 MinGW...
if not exist "%QT_PATH%\..\..\Tools\mingw*" (
    echo 正在安装 MinGW...
    aqt install-tool windows desktop %QT_VERSION% mingw_64 -O "%INSTALL_DIR%"
    
    if %errorlevel% neq 0 (
        echo [错误] MinGW 安装失败
        pause
        exit /b 1
    )
    
    echo MinGW 安装成功
) else (
    echo MinGW 已安装
)
echo.

REM 设置 MinGW 路径
for /d %%d in ("%INSTALL_DIR%\Tools\mingw*") do set "MINGW_PATH=%%d\bin"
set "PATH=%MINGW_PATH%;%PATH%"

REM 验证安装
echo [5/6] 验证安装...
where cmake >nul 2>nul && echo   ✓ CMake 已就绪 || echo   ✗ CMake 未就绪
where qmake >nul 2>nul && echo   ✓ Qt 已就绪 || echo   ✗ Qt 未就绪
where g++ >nul 2>nul && echo   ✓ MinGW 已就绪 || echo   ✗ MinGW 未就绪
echo.

REM 编译项目
echo [6/6] 编译项目...
cd /d "%~dp0"

if not exist build mkdir build
cd build

cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="%QT_PATH%" -DCMAKE_CXX_COMPILER="%MINGW_PATH%\g++.exe"
if %errorlevel% neq 0 (
    echo [错误] CMake 配置失败
    pause
    exit /b 1
)

cmake --build . --config Release
if %errorlevel% neq 0 (
    echo [错误] 编译失败
    pause
    exit /b 1
)

cd ..

echo.
echo ========================================
echo 安装和编译完成！
echo ========================================
echo.
echo 可执行文件位置: build\PhysicsBlackboard.exe
echo.
echo 安装目录: %INSTALL_DIR%
echo Qt 版本: %QT_VERSION%
echo CMake 版本: %CMAKE_VERSION%
echo.
echo 按任意键运行程序...
pause >nul

REM 运行程序
start build\PhysicsBlackboard.exe