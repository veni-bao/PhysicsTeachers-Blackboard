@echo off
REM Physics Blackboard Test Build Script
REM 此脚本用于编译测试程序

echo ========================================
echo 物理教学黑板 - 测试编译脚本
echo ========================================
echo.

REM 编译逻辑测试程序
echo [1/2] 编译逻辑测试程序...
g++ -std=c++17 test_logic.cpp -o test_logic.exe
if %errorlevel% neq 0 (
    echo [错误] 编译失败
    pause
    exit /b 1
)
echo 编译成功
echo.

REM 运行测试
echo [2/2] 运行逻辑测试...
echo.
test_logic.exe
if %errorlevel% neq 0 (
    echo.
    echo [错误] 测试失败
    pause
    exit /b 1
)

echo.
echo ========================================
echo 所有测试通过！
echo ========================================
echo.
pause