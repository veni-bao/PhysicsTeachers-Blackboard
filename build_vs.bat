@echo off
REM Physics Blackboard Build Script for Visual Studio
REM 此脚本用于使用 Visual Studio 编译物理教学黑板项目

echo ========================================
echo 物理教学黑板 - Visual Studio 编译脚本
echo ========================================
echo.

REM 检查 CMake 是否安装
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo [错误] 未找到 CMake，请先安装 CMake
    echo 下载地址: https://cmake.org/download/
    pause
    exit /b 1
)

echo [1/4] 检查 CMake... OK
echo.

REM 检查 Visual Studio 是否安装
where devenv >nul 2>nul
if %errorlevel% neq 0 (
    echo [警告] 未找到 Visual Studio
    echo 请确保已安装 Visual Studio 2019 或更高版本
    echo.
)

REM 创建构建目录
if not exist build_vs mkdir build_vs
echo [2/4] 创建构建目录... OK
echo.

REM 配置项目
echo [3/4] 配置项目...
cd build_vs
cmake .. -G "Visual Studio 17 2022" -A x64
if %errorlevel% neq 0 (
    echo [错误] CMake 配置失败
    echo 请检查 Qt 和 Visual Studio 是否正确安装
    pause
    exit /b 1
)
echo CMake 配置成功
echo.

REM 编译项目
echo [4/4] 编译项目...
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
echo 可执行文件位置: build_vs\Release\PhysicsBlackboard.exe
echo.
echo 按任意键运行程序...
pause >nul

REM 运行程序
start build_vs\Release\PhysicsBlackboard.exe