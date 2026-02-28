@echo off
REM Physics Blackboard 便携版打包脚本
REM 此脚本将创建一个包含所有依赖的便携版，无需安装即可运行

setlocal EnableDelayedExpansion

echo ========================================
echo 物理教学黑板 - 便携版打包脚本
echo ========================================
echo.

REM 设置变量
set "PROJECT_DIR=%~dp0"
set "BUILD_DIR=%PROJECT_DIR%build"
set "PORTABLE_DIR=%PROJECT_DIR%PhysicsBlackboard_Portable"
set "EXE_NAME=PhysicsBlackboard.exe"

REM 检查构建目录
if not exist "%BUILD_DIR%\%EXE_NAME%" (
    echo [错误] 未找到编译后的可执行文件
    echo 请先运行 build.bat 或 auto_install.bat 编译项目
    pause
    exit /b 1
)

echo [1/5] 清理旧的便携版目录...
if exist "%PORTABLE_DIR%" (
    rmdir /s /q "%PORTABLE_DIR%"
)
mkdir "%PORTABLE_DIR%"
echo 完成
echo.

echo [2/5] 复制可执行文件...
copy "%BUILD_DIR%\%EXE_NAME%" "%PORTABLE_DIR%\" >nul
echo 完成
echo.

echo [3/5] 复制 Qt 依赖库...
REM 使用 windeployqt 工具自动复制 Qt 依赖
REM 需要在 PATH 中找到 windeployqt
where windeployqt >nul 2>nul
if %errorlevel% neq 0 (
    echo [警告] 未找到 windeployqt 工具
    echo 尝试从 Qt 安装目录查找...
    
    REM 尝试常见的 Qt 安装路径
    for /d %%d in ("C:\Qt\6.*\mingw_64\bin") do (
        if exist "%%d\windeployqt.exe" (
            set "WINDEPLOYQT=%%d\windeployqt.exe"
            goto :found_windeployqt
        )
    )
    
    for /d %%d in ("D:\Qt\6.*\mingw_64\bin") do (
        if exist "%%d\windeployqt.exe" (
            set "WINDEPLOYQT=%%d\windeployqt.exe"
            goto :found_windeployqt
        )
    )
    
    for /d %%d in ("%USERPROFILE%\PhysicsBlackboard\6.*\mingw_64\bin") do (
        if exist "%%d\windeployqt.exe" (
            set "WINDEPLOYQT=%%d\windeployqt.exe"
            goto :found_windeployqt
        )
    )
    
    echo [错误] 无法找到 windeployqt 工具
    echo 请确保 Qt 已正确安装
    pause
    exit /b 1
    
    :found_windeployqt
)

echo 使用 windeployqt: %WINDEPLOYQT%
"%WINDEPLOYQT%" "%PORTABLE_DIR%\%EXE_NAME%" --release --no-translations
if %errorlevel% neq 0 (
    echo [错误] windeployqt 执行失败
    pause
    exit /b 1
)
echo 完成
echo.

echo [4/5] 复制 MinGW 运行时库...
REM 复制 MinGW 运行时库
where windeployqt >nul 2>nul
if %errorlevel% equ 0 (
    REM 从 windeployqt 的目录推断 MinGW 路径
    for %%d in ("%WINDEPLOYQT%") do set "QT_BIN_DIR=%%~dpd"
    
    REM 查找 MinGW 工具目录
    for /d %%d in ("%QT_BIN_DIR:~0,-5%Tools\mingw*") do (
        if exist "%%d\bin\libgcc_s_seh-1.dll" (
            copy "%%d\bin\libgcc_s_seh-1.dll" "%PORTABLE_DIR%\" >nul 2>&1
            copy "%%d\bin\libstdc++-6.dll" "%PORTABLE_DIR%\" >nul 2>&1
            copy "%%d\bin\libwinpthread-1.dll" "%PORTABLE_DIR%\" >nul 2>&1
            echo 已复制 MinGW 运行时库
            goto :mingw_done
        )
    )
    :mingw_done
)
echo.

echo [5/5] 创建启动脚本和说明文件...
REM 创建启动脚本
(
echo @echo off
echo start "" "%EXE_NAME%"
) > "%PORTABLE_DIR%\启动.bat"

REM 创建说明文件
(
echo 物理教学黑板 - 便携版
echo ========================
echo.
echo 使用说明：
echo 1. 直接双击 "启动.bat" 或 "%EXE_NAME%" 运行程序
echo 2. 无需安装任何依赖
echo 3. 可以将整个文件夹复制到任何位置使用
echo.
echo 系统要求：
echo - Windows 10 或更高版本
echo.
echo 版本信息：
echo - Qt 6.x
echo - MinGW 编译器
echo.
echo 如遇问题，请访问项目主页获取支持。
) > "%PORTABLE_DIR%\使用说明.txt"

echo 完成
echo.

echo ========================================
echo 便携版打包完成！
echo ========================================
echo.
echo 便携版位置: %PORTABLE_DIR%
echo.
echo 文件夹内容：
dir "%PORTABLE_DIR%" /b
echo.
echo 您可以将整个 "%PORTABLE_DIR%" 文件夹
echo 复制到任何位置或分享给其他人使用。
echo.
echo 按任意键打开便携版目录...
pause >nul

explorer "%PORTABLE_DIR%"