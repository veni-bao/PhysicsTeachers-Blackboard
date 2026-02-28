# Portable Version Verification Script
$portableDir = "D:\blackboard\PhysicsBlackboard_Portable"

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Physics Blackboard - Portable Verification" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Check executable
Write-Host "[1/5] Checking executable..." -ForegroundColor Yellow
if (Test-Path "$portableDir\PhysicsBlackboard.exe") {
    Write-Host "  [OK] PhysicsBlackboard.exe exists" -ForegroundColor Green
} else {
    Write-Host "  [FAIL] PhysicsBlackboard.exe not found" -ForegroundColor Red
    exit 1
}

# Check Qt core libraries
Write-Host "[2/5] Checking Qt core libraries..." -ForegroundColor Yellow
$qtLibs = @("Qt6Core.dll", "Qt6Gui.dll", "Qt6Widgets.dll")
foreach ($lib in $qtLibs) {
    if (Test-Path "$portableDir\$lib") {
        Write-Host "  [OK] $lib exists" -ForegroundColor Green
    } else {
        Write-Host "  [FAIL] $lib not found" -ForegroundColor Red
        exit 1
    }
}

# Check MinGW runtime libraries
Write-Host "[3/5] Checking MinGW runtime libraries..." -ForegroundColor Yellow
$mingwLibs = @("libgcc_s_seh-1.dll", "libstdc++-6.dll", "libwinpthread-1.dll")
foreach ($lib in $mingwLibs) {
    if (Test-Path "$portableDir\$lib") {
        Write-Host "  [OK] $lib exists" -ForegroundColor Green
    } else {
        Write-Host "  [FAIL] $lib not found" -ForegroundColor Red
        exit 1
    }
}

# Check Qt plugins
Write-Host "[4/5] Checking Qt plugins..." -ForegroundColor Yellow
$plugins = @("platforms\qwindows.dll", "imageformats\qjpeg.dll", "iconengines\qsvgicon.dll")
foreach ($plugin in $plugins) {
    if (Test-Path "$portableDir\$plugin") {
        Write-Host "  [OK] $plugin exists" -ForegroundColor Green
    } else {
        Write-Host "  [FAIL] $plugin not found" -ForegroundColor Red
        exit 1
    }
}

# Check launch script and readme
Write-Host "[5/5] Checking launch script and readme..." -ForegroundColor Yellow
if (Test-Path "$portableDir\启动.bat") {
    Write-Host "  [OK] 启动.bat exists" -ForegroundColor Green
} else {
    Write-Host "  [FAIL] 启动.bat not found" -ForegroundColor Red
}

if (Test-Path "$portableDir\使用说明.txt") {
    Write-Host "  [OK] 使用说明.txt exists" -ForegroundColor Green
} else {
    Write-Host "  [FAIL] 使用说明.txt not found" -ForegroundColor Red
}

# Count files and calculate size
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Portable Version Statistics" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan

$fileCount = (Get-ChildItem $portableDir -Recurse | Measure-Object).Count
$sizeMB = (Get-ChildItem $portableDir -Recurse | Measure-Object -Property Length -Sum).Sum / 1MB

Write-Host "Total files: $fileCount"
Write-Host "Total size: $([math]::Round($sizeMB, 2)) MB"
Write-Host ""

Write-Host "========================================" -ForegroundColor Green
Write-Host "[SUCCESS] Portable version verified!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Green
Write-Host ""
Write-Host "Location: $portableDir"
Write-Host ""
Write-Host "Usage:"
Write-Host "  1. Double-click '启动.bat' to run"
Write-Host "  2. Or double-click 'PhysicsBlackboard.exe'"
Write-Host ""
Write-Host "You can copy the entire folder to any location!" -ForegroundColor Yellow