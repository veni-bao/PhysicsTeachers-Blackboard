@echo off
REM Physics Blackboard Build Script
REM 此脚本用于编译物理教学黑板项目

echo ========================================
echo 物理教学黑板 - 编译脚本
echo ========================================
echo.

REM 设置 Qt 路径
set QT_PATH=D:\Qt\6.10.2\mingw_64
set MINGW_PATH=D:\Qt\Tools\mingw1310_64\bin

REM 设置 PATH
set PATH=%MINGW_PATH%;%QT_PATH%\bin;%PATH%

REM 检查 CMake 是否安装
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo [错误] 未找到 CMake，请先安装 CMake
    echo 下载地址: https://cmake.org/download/
    pause
    exit /b 1
)

echo [1/5] 检查 CMake... OK
echo.

REM 检查 Qt 是否安装
if not exist "%QT_PATH%" (
    echo [错误] 未找到 Qt 6.10.2
    echo 请确保 Qt 6.10.2 安装在 D:\Qt\6.10.2\mingw_64
    pause
    exit /b 1
)

echo [2/5] 检查 Qt 6.10.2... OK
echo.

REM 检查 MinGW 编译器是否安装
if not exist "%MINGW_PATH%\g++.exe" (
    echo [错误] 未找到 MinGW 编译器
    echo 请确保 MinGW 13.10.0 安装在 D:\Qt\Tools\mingw1310_64\bin
    pause
    exit /b 1
)

echo [3/5] 检查 MinGW 编译器... OK
echo.

REM 创建构建目录
if not exist build mkdir build
echo [4/5] 创建构建目录... OK
echo.

REM 配置项目
echo [5/5] 配置项目...
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="%QT_PATH%" -DCMAKE_CXX_COMPILER="%MINGW_PATH%\g++.exe"
if %errorlevel% neq 0 (
    echo [错误] CMake 配置失败
    echo 请检查 Qt 和 MinGW 是否正确安装
    pause
    exit /b 1
)
echo CMake 配置成功
echo.

REM 编译项目
echo 编译项目...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo [错误] 编译失败
    pause
    exit /b 1
)
echo 编译成功
echo.

cd ..

echo ========================================
echo 编译完成！
echo ========================================
echo.
echo 可执行文件位置: build\PhysicsBlackboard.exe
echo.
echo 按任意键运行程序...
pause >nul

REM 运行程序
start build\PhysicsBlackboard.exe