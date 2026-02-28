# 物理教学黑板 (Physics Blackboard)

一个基于 C++ 和 Qt 6 的物理教学黑板应用，支持手绘、图形绘制、背景管理以及高级的复制粘贴功能。纯Vibe coding搭建，平台是免费的iflow,模型

## 平台
windows10/11

## 功能特性

### 基础功能
- ✅ 鼠标画笔绘制
- ✅ 多种颜色选择（红、绿、蓝、黄、白等）
- ✅ 橡皮擦功能
- ✅ 基本图形绘制（直线、矩形、圆形、箭头）
- ✅ 线宽调节（1-50像素）

### 背景管理
- ✅ 纯黑/纯白背景切换
- ✅ 导入照片作为黑板背景
- ✅ 图片自动缩放适配画布

### 高级功能
- ✅ 框选黑板内容
- ✅ 复制选中内容
- ✅ 粘贴到鼠标选中位置
- ✅ 支持背景内容复制粘贴

## 系统要求

- Windows 10 或更高版本
- 互联网连接（用于自动下载依赖）

## 安装方式

本项目提供三种安装方式，推荐按顺序尝试：

### 方式一：自动安装（推荐）⭐

**适合人群：** 不想手动配置环境的用户

**特点：**
- ✅ 自动检测并安装所有依赖（Qt、CMake、MinGW）
- ✅ 无需手动配置环境变量
- ✅ 一键完成安装和编译
- ✅ 首次运行需要下载约 1GB 的依赖，后续可复用

**步骤：**
1. 右键点击 `auto_install.bat`，选择"以管理员身份运行"
2. 等待自动下载和安装依赖（可能需要 10-30 分钟，取决于网络速度）
3. 安装完成后会自动运行程序

**注意事项：**
- 需要管理员权限
- 需要稳定的网络连接
- 依赖会安装到 `%USERPROFILE%\PhysicsBlackboard` 目录
- 如果已有 Python 和 pip，安装速度会更快

---

### 方式二：便携版（无需安装）📦

**适合人群：** 想要快速试用或分享给他人使用

**特点：**
- ✅ 无需安装任何依赖
- ✅ 下载即用，双击运行
- ✅ 可以复制到 U 盘或任何位置
- ✅ 适合分享给其他用户

**获取方式：**

**选项 A：使用打包脚本（如果您已编译了项目）**
1. 先运行 `auto_install.bat` 或 `build.bat` 编译项目
2. 运行 `package_portable.bat`
3. 等待打包完成，便携版会生成在 `PhysicsBlackboard_Portable` 文件夹中
4. 将整个文件夹复制到任何位置使用

**选项 B：从发布页面下载（推荐）**
- 访问项目发布页面下载预打包的便携版
- 解压后直接运行 `启动.bat` 或 `PhysicsBlackboard.exe`

**注意事项：**
- 便携版体积较大（约 100-200MB）
- 首次运行可能需要防火墙/杀毒软件允许

---

### 方式三：手动安装（高级用户）🔧

**适合人群：** 开发者或需要自定义配置的用户

**特点：**
- ✅ 完全控制安装位置和版本
- ✅ 适合开发环境
- ✅ 需要手动配置环境变量

**步骤：**

#### 1. 安装 Qt 6

**方法一：使用 Qt 在线安装器（推荐）**
1. 下载 Qt 在线安装器：https://www.qt.io/download-qt-installer
2. 运行安装器，选择 "Custom Installation"
3. 选择 Qt 6.x 版本（推荐 6.5 或更高）
4. 选择 MinGW 编译器（推荐 MinGW 11.2.0 64-bit）
5. 完成安装

**方法二：使用 vcpkg**
```bash
vcpkg install qt6:x64-windows
```

#### 2. 配置环境变量

确保 Qt 的 bin 目录在 PATH 环境变量中：
```
C:\Qt\6.x.x\mingw_64\bin
```

#### 3. 编译项目

**使用 MinGW：**
```bash
# 进入项目目录
cd D:\blackboard

# 创建构建目录
mkdir build
cd build

# 配置项目
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"

# 编译
cmake --build . --config Release

# 运行
.\Release\PhysicsBlackboard.exe
```

**使用 Visual Studio：**
```bash
# 配置项目
cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2019_64"

# 编译
cmake --build . --config Release

# 运行
.\Release\PhysicsBlackboard.exe
```

**或使用提供的构建脚本：**
- `build.bat` - 使用 MinGW 编译
- `build_vs.bat` - 使用 Visual Studio 编译

---

## 安装方式对比

| 特性 | 自动安装 | 便携版 | 手动安装 |
|------|---------|--------|---------|
| 难度 | ⭐ 简单 | ⭐⭐ 超简单 | ⭐⭐⭐ 复杂 |
| 首次运行时间 | 10-30分钟 | 1分钟 | 30分钟-1小时 |
| 需要网络 | 是 | 否 | 是 |
| 需要管理员权限 | 是 | 否 | 是 |
| 适合开发 | 否 | 否 | 是 |
| 可分享 | 否 | 是 | 否 |
| 磁盘占用 | ~1GB | ~200MB | ~1GB |

### 1. 安装 Qt 6

#### 方法一：使用 Qt 在线安装器（推荐）
1. 下载 Qt 在线安装器：https://www.qt.io/download-qt-installer
2. 运行安装器，选择 "Custom Installation"
3. 选择 Qt 6.x 版本（推荐 6.5 或更高）
4. 选择 MinGW 编译器（推荐 MinGW 11.2.0 64-bit）
5. 完成安装

#### 方法二：使用 vcpkg
```bash
vcpkg install qt6:x64-windows
```

### 2. 配置环境变量

确保 Qt 的 bin 目录在 PATH 环境变量中：
```
C:\Qt\6.x.x\mingw_64\bin
```

### 3. 编译项目

```bash
# 进入项目目录
cd D:\blackboard

# 创建构建目录
mkdir build
cd build

# 配置项目（使用 MinGW）
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"

# 编译
cmake --build . --config Release

# 运行
.\Release\PhysicsBlackboard.exe
```

或者使用 Visual Studio：
```bash
# 配置项目（使用 Visual Studio）
cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2019_64"

# 编译
cmake --build . --config Release

# 运行
.\Release\PhysicsBlackboard.exe
```

## 使用说明

### 工具栏快捷键

- **P** - 画笔工具
- **E** - 橡皮擦工具
- **L** - 直线工具
- **R** - 矩形工具
- **C** - 圆形工具
- **A** - 箭头工具
- **S** - 选择工具
- **K** - 颜色选择

### 操作快捷键

- **Ctrl+C** - 复制选中内容
- **Ctrl+V** - 粘贴
- **Ctrl+Z** - 撤销（暂未实现）
- **Ctrl+Y** - 重做（暂未实现）
- **Ctrl+I** - 导入图片
- **Ctrl+Delete** - 清空画布

### 使用流程

1. **绘制内容**
   - 选择画笔工具
   - 选择颜色和线宽
   - 在画布上拖拽绘制

2. **绘制图形**
   - 选择相应的图形工具（直线、矩形、圆形、箭头）
   - 在画布上拖拽绘制图形

3. **切换背景**
   - 点击工具栏的"黑色背景"或"白色背景"按钮
   - 或使用菜单栏的"视图"菜单

4. **导入图片背景**
   - 点击"导入图片"按钮
   - 选择要导入的图片文件
   - 图片会自动缩放并居中显示

5. **框选复制粘贴**
   - 选择选择工具（S键）
   - 在画布上拖拽框选要复制的内容
   - 点击"复制"按钮（Ctrl+C）
   - 点击"粘贴"按钮（Ctrl+V）
   - 移动鼠标到要粘贴的位置
   - 点击确认粘贴

6. **橡皮擦**
   - 选择橡皮擦工具（E键）
   - 调整线宽以控制擦除范围
   - 在画布上拖拽擦除内容

## 项目结构

```
D:\blackboard\
├── CMakeLists.txt          # CMake 配置文件
├── main.cpp                 # 程序入口
├── README.md                # 项目说明文档
├── test_simulation.cpp      # 模拟用户测试代码
├── auto_install.bat         # 自动安装脚本（推荐）
├── build.bat                # MinGW 编译脚本
├── build_vs.bat             # Visual Studio 编译脚本
├── package_portable.bat     # 便携版打包脚本
├── src/                     # 源代码目录
│   ├── mainwindow.h/cpp     # 主窗口
│   ├── canvaswidget.h/cpp   # 画布组件
│   ├── drawingengine.h/cpp  # 绘图引擎
│   ├── layermanager.h/cpp   # 图层管理器
│   ├── selectionmanager.h/cpp # 选择管理器
│   └── shapes.h/cpp         # 图形数据结构
└── .iflow/                  # iFlow 记忆化目录
    └── memory.md            # 项目记忆化文档
```

## 技术架构

### 核心组件

1. **CanvasWidget**: 核心画布组件，处理鼠标事件和渲染
2. **DrawingEngine**: 绘图引擎，管理工具和绘制状态
3. **LayerManager**: 图层管理器，分离背景层和绘图层
4. **SelectionManager**: 选择管理器，处理框选和复制粘贴
5. **Shape/Stroke**: 图形和笔画数据结构

### 图层架构

```
选择层（顶部，临时）
├── 选择框
├── 粘贴预览
绘图层（中间）
├── 笔画路径集合
├── 图形对象集合
背景层（底部）
├── 纯色层 或 图片层
```

## 测试

项目包含模拟用户测试代码，可以自动测试各项功能：

```bash
# 编译测试程序
cd build
cmake --build . --target test_simulation

# 运行测试
.\Debug\test_simulation.exe
```

测试覆盖：
1. 基础画笔绘制
2. 颜色切换
3. 橡皮擦功能
4. 图形绘制
5. 线宽调节
6. 背景切换
7. 框选复制粘贴
8. 图片背景
9. 图片背景复制粘贴
10. 清空画布

## 已知问题

1. 撤销/重做功能暂未实现
2. 保存/加载功能暂未实现
3. 图形大小调节功能简化，暂不支持拖拽控制点

## 待办事项

- [ ] 实现撤销/重做功能
- [ ] 实现保存/加载黑板内容
- [ ] 实现图形拖拽调整大小
- [ ] 优化性能（双缓冲、脏矩形）
- [ ] UI 美化
- [ ] 支持压感笔

## 许可证

本项目仅供学习和教学使用。

## 作者

Created by iFlow CLI

## 更新日志

### 2026-02-08
- 初始版本发布
- 实现所有核心功能
- 完成基础测试
- 添加自动安装脚本 `auto_install.bat`
- 添加便携版打包脚本 `package_portable.bat`
- 实现颜色选择功能增强
- 实现背景切换时自动调整笔迹颜色