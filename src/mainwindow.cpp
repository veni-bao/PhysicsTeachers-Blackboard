#include "mainwindow.h"
#include <QMenuBar>
#include <QMenu>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QLabel>
#include <QInputDialog>
#include <QLineEdit>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , currentColor(Qt::white)
    , currentBackgroundColor(Qt::black)
{
    // 创建画布管理器
    canvasManager = new CanvasManager(this);
    
    // 创建画布Tab控件
    canvasTabWidget = new QTabWidget(this);
    canvasTabWidget->setTabsClosable(true);
    setCentralWidget(canvasTabWidget);
    
    // 连接Tab切换信号
    connect(canvasTabWidget, &QTabWidget::currentChanged, this, &MainWindow::onCanvasSwitched);
    connect(canvasTabWidget, &QTabWidget::tabCloseRequested, this, [this](int index) {
        if (canvasManager->getCanvasCount() > 1) {
            canvasManager->deleteCanvas(index);
            canvasTabWidget->removeTab(index);
        }
    });
    
    // 创建画布切换下拉框
    canvasComboBox = new QComboBox(this);
    connect(canvasComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &MainWindow::onCanvasSwitched);
    
    // 创建默认画布
    createActions();
    createToolBar();
    createMenuBar();
    onNewCanvas();
    
    // 设置初始工具
    onPenTool();
    
    // 更新颜色按钮状态
    updateColorButtonStates();
}

MainWindow::~MainWindow()
{
}

void MainWindow::createActions()
{
    // 工具动作
    penAction = new QAction("画笔", this);
    penAction->setCheckable(true);
    penAction->setShortcut(QKeySequence("P"));
    connect(penAction, &QAction::triggered, this, &MainWindow::onPenTool);
    
    eraserAction = new QAction("橡皮擦", this);
    eraserAction->setCheckable(true);
    eraserAction->setShortcut(QKeySequence("E"));
    connect(eraserAction, &QAction::triggered, this, &MainWindow::onEraserTool);
    
    lineAction = new QAction("直线", this);
    lineAction->setCheckable(true);
    lineAction->setShortcut(QKeySequence("L"));
    connect(lineAction, &QAction::triggered, this, &MainWindow::onLineTool);
    
    rectAction = new QAction("矩形", this);
    rectAction->setCheckable(true);
    rectAction->setShortcut(QKeySequence("R"));
    connect(rectAction, &QAction::triggered, this, &MainWindow::onRectTool);
    
    circleAction = new QAction("圆形", this);
    circleAction->setCheckable(true);
    circleAction->setShortcut(QKeySequence("C"));
    connect(circleAction, &QAction::triggered, this, &MainWindow::onCircleTool);
    
    arrowAction = new QAction("箭头", this);
    arrowAction->setCheckable(true);
    arrowAction->setShortcut(QKeySequence("A"));
    connect(arrowAction, &QAction::triggered, this, &MainWindow::onArrowTool);
    
    triangleAction = new QAction("三角形", this);
    triangleAction->setCheckable(true);
    triangleAction->setShortcut(QKeySequence("T"));
    connect(triangleAction, &QAction::triggered, this, &MainWindow::onTriangleTool);
    
    selectAction = new QAction("选择", this);
    selectAction->setCheckable(true);
    selectAction->setShortcut(QKeySequence("S"));
    connect(selectAction, &QAction::triggered, this, &MainWindow::onSelectTool);
    
    vectorAction = new QAction("矢量", this);
    vectorAction->setCheckable(true);
    vectorAction->setShortcut(QKeySequence("V"));
    connect(vectorAction, &QAction::triggered, this, &MainWindow::onVectorTool);
    
    rotateAction = new QAction("旋转", this);
    rotateAction->setCheckable(true);
    rotateAction->setShortcut(QKeySequence("O"));
    connect(rotateAction, &QAction::triggered, this, &MainWindow::onRotateTool);
    
    placeImageAction = new QAction("放置图片", this);
    placeImageAction->setCheckable(true);
    placeImageAction->setShortcut(QKeySequence("I"));
    connect(placeImageAction, &QAction::triggered, this, &MainWindow::onPlaceImageTool);
    
    cropAreaAction = new QAction("截取区域", this);
    cropAreaAction->setCheckable(true);
    cropAreaAction->setShortcut(QKeySequence("X"));
    connect(cropAreaAction, &QAction::triggered, this, &MainWindow::onCropAreaTool);
    
    // 颜色动作
    colorAction = new QAction("颜色", this);
    colorAction->setShortcut(QKeySequence("K"));
    connect(colorAction, &QAction::triggered, this, &MainWindow::onColorChanged);
    
    // 预设颜色按钮
    QList<QPair<QString, QColor>> presetColors = {
        {"白", Qt::white},
        {"黑", Qt::black},
        {"红", Qt::red},
        {"绿", Qt::green},
        {"蓝", Qt::blue},
        {"黄", Qt::yellow},
        {"青", Qt::cyan},
        {"紫", Qt::magenta}
    };
    
    for (const auto& preset : presetColors) {
        QAction* colorBtn = new QAction(preset.first, this);
        colorBtn->setCheckable(true);
        colorBtn->setData(preset.second);
        connect(colorBtn, &QAction::triggered, this, [this, preset]() {
            currentColor = preset.second;
            canvas->setColor(currentColor);
            updateColorButtonStates();
        });
        colorActions.append(colorBtn);
    }
    
    blackBackgroundAction = new QAction("黑色背景", this);
    connect(blackBackgroundAction, &QAction::triggered, this, &MainWindow::onBlackBackground);
    
    whiteBackgroundAction = new QAction("白色背景", this);
    connect(whiteBackgroundAction, &QAction::triggered, this, &MainWindow::onWhiteBackground);
    
    // 操作动作
    clearAction = new QAction("清空画布", this);
    clearAction->setShortcut(QKeySequence("Ctrl+Delete"));
    connect(clearAction, &QAction::triggered, this, &MainWindow::onClearCanvas);
    
    importImageAction = new QAction("导入图片", this);
    importImageAction->setShortcut(QKeySequence("Ctrl+I"));
    connect(importImageAction, &QAction::triggered, this, &MainWindow::onImportImage);
    
    copyAction = new QAction("复制", this);
    copyAction->setShortcut(QKeySequence("Ctrl+C"));
    connect(copyAction, &QAction::triggered, this, &MainWindow::onCopySelection);
    
    pasteAction = new QAction("粘贴", this);
    pasteAction->setShortcut(QKeySequence("Ctrl+V"));
    connect(pasteAction, &QAction::triggered, this, &MainWindow::onPasteSelection);
    
    undoAction = new QAction("撤销", this);
    undoAction->setShortcut(QKeySequence("Ctrl+Z"));
    connect(undoAction, &QAction::triggered, this, &MainWindow::onUndo);
    
    redoAction = new QAction("重做", this);
    redoAction->setShortcut(QKeySequence("Ctrl+Y"));
    connect(redoAction, &QAction::triggered, this, &MainWindow::onRedo);
    
    // 矢量设置动作
    setVectorLabelAction = new QAction("设置矢量标签", this);
    setVectorLabelAction->setShortcut(QKeySequence("Ctrl+Shift+L"));
    connect(setVectorLabelAction, &QAction::triggered, this, &MainWindow::onSetVectorLabel);
    
    toggleVectorComponentsAction = new QAction("显示/隐藏分量", this);
    toggleVectorComponentsAction->setShortcut(QKeySequence("Ctrl+Shift+C"));
    toggleVectorComponentsAction->setCheckable(true);
    connect(toggleVectorComponentsAction, &QAction::triggered, this, &MainWindow::onToggleVectorComponents);
    
    // 画布管理动作
    newCanvasAction = new QAction("新建画布", this);
    newCanvasAction->setShortcut(QKeySequence("Ctrl+N"));
    connect(newCanvasAction, &QAction::triggered, this, &MainWindow::onNewCanvas);
    
    deleteCanvasAction = new QAction("删除画布", this);
    connect(deleteCanvasAction, &QAction::triggered, this, &MainWindow::onDeleteCanvas);
    
    exportCanvasAction = new QAction("导出画布", this);
    exportCanvasAction->setShortcut(QKeySequence("Ctrl+E"));
    connect(exportCanvasAction, &QAction::triggered, this, &MainWindow::onExportCanvas);
    
    exportAllCanvasesAction = new QAction("导出所有画布", this);
    connect(exportAllCanvasesAction, &QAction::triggered, this, &MainWindow::onExportAllCanvases);
}

void MainWindow::createToolBar()
{
    toolBar = addToolBar("工具栏");
    
    // 添加工具按钮
    toolBar->addAction(penAction);
    toolBar->addAction(eraserAction);
    toolBar->addSeparator();
    toolBar->addAction(lineAction);
    toolBar->addAction(rectAction);
    toolBar->addAction(circleAction);
    toolBar->addAction(arrowAction);
    toolBar->addAction(triangleAction);
    toolBar->addSeparator();
    toolBar->addAction(selectAction);
    toolBar->addAction(vectorAction);
    toolBar->addAction(rotateAction);
    toolBar->addAction(placeImageAction);
    toolBar->addAction(cropAreaAction);
    toolBar->addSeparator();
    
    // 添加预设颜色按钮
    for (QAction* colorBtn : colorActions) {
        toolBar->addAction(colorBtn);
    }
    
toolBar->addSeparator();
    
    // 添加画布切换控件
    QLabel* canvasLabel = new QLabel("画布:", this);
    toolBar->addWidget(canvasLabel);
    toolBar->addWidget(canvasComboBox);
    
    toolBar->addSeparator();
    
    // 添加线宽控件
    QLabel* lineWidthLabel = new QLabel("线宽:", this);
    toolBar->addWidget(lineWidthLabel);
    
    lineWidthSpinBox = new QSpinBox(this);
    lineWidthSpinBox->setRange(1, 50);
    lineWidthSpinBox->setValue(3);
    connect(lineWidthSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), 
            this, &MainWindow::onLineWidthChanged);
    toolBar->addWidget(lineWidthSpinBox);
    
    toolBar->addSeparator();
    
    // 添加背景按钮
    toolBar->addAction(blackBackgroundAction);
    toolBar->addAction(whiteBackgroundAction);
    toolBar->addSeparator();
    
    // 添加操作按钮
    toolBar->addAction(clearAction);
    toolBar->addAction(importImageAction);
    toolBar->addSeparator();
    toolBar->addAction(copyAction);
    toolBar->addAction(pasteAction);
    toolBar->addSeparator();
    toolBar->addAction(undoAction);
    toolBar->addAction(redoAction);
}

void MainWindow::createMenuBar()
{
    // 文件菜单
    QMenu* fileMenu = menuBar()->addMenu("文件(&F)");
    fileMenu->addAction(importImageAction);
    fileMenu->addSeparator();
    fileMenu->addAction(clearAction);
    
    // 编辑菜单
    QMenu* editMenu = menuBar()->addMenu("编辑(&E)");
    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);
    editMenu->addSeparator();
    editMenu->addAction(copyAction);
    editMenu->addAction(pasteAction);
    
    // 工具菜单
    QMenu* toolsMenu = menuBar()->addMenu("工具(&T)");
    
    // 画布菜单
    QMenu* canvasMenu = menuBar()->addMenu("画布(&C)");
    canvasMenu->addAction(newCanvasAction);
    canvasMenu->addAction(deleteCanvasAction);
    canvasMenu->addSeparator();
    canvasMenu->addAction(exportCanvasAction);
    canvasMenu->addAction(exportAllCanvasesAction);
    toolsMenu->addAction(penAction);
    toolsMenu->addAction(eraserAction);
    toolsMenu->addSeparator();
    toolsMenu->addAction(lineAction);
    toolsMenu->addAction(rectAction);
    toolsMenu->addAction(circleAction);
    toolsMenu->addAction(arrowAction);
    toolsMenu->addSeparator();
    toolsMenu->addAction(selectAction);
    
    // 视图菜单
    QMenu* viewMenu = menuBar()->addMenu("视图(&V)");
    viewMenu->addAction(blackBackgroundAction);
    viewMenu->addAction(whiteBackgroundAction);
    viewMenu->addSeparator();
    viewMenu->addAction(colorAction);
}

void MainWindow::onPenTool()
{
    // 取消其他工具的选中状态
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    penAction->setChecked(true);
    
    canvas->setTool(DrawingEngine::Tool::Pen);
    canvas->setColor(currentColor);
}

void MainWindow::onEraserTool()
{
    penAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    eraserAction->setChecked(true);
    
    canvas->setTool(DrawingEngine::Tool::Eraser);
}

void MainWindow::onLineTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    lineAction->setChecked(true);
    
    canvas->setTool(DrawingEngine::Tool::Line);
    canvas->setColor(currentColor);
}

void MainWindow::onRectTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    rectAction->setChecked(true);
    
    canvas->setTool(DrawingEngine::Tool::Rect);
    canvas->setColor(currentColor);
}

void MainWindow::onCircleTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    circleAction->setChecked(true);
    
    canvas->setTool(DrawingEngine::Tool::Circle);
    canvas->setColor(currentColor);
}

void MainWindow::onArrowTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    selectAction->setChecked(false);
    triangleAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    arrowAction->setChecked(true);
    
    canvas->setTool(DrawingEngine::Tool::Arrow);
    canvas->setColor(currentColor);
}

void MainWindow::onTriangleTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    triangleAction->setChecked(true);
    
    canvas->setTool(DrawingEngine::Tool::Triangle);
    canvas->setColor(currentColor);
}

void MainWindow::onSelectTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(true);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    
    canvas->setTool(DrawingEngine::Tool::Select);
}

void MainWindow::onVectorTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(true);
    rotateAction->setChecked(false);
    
    canvas->setTool(DrawingEngine::Tool::Vector);
}

void MainWindow::onRotateTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(true);
    placeImageAction->setChecked(false);
    cropAreaAction->setChecked(false);
    
    canvas->setTool(DrawingEngine::Tool::Rotate);
}

void MainWindow::onPlaceImageTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    placeImageAction->setChecked(true);
    cropAreaAction->setChecked(false);
    
    canvas->setTool(DrawingEngine::Tool::PlaceImage);
}

void MainWindow::onCropAreaTool()
{
    penAction->setChecked(false);
    eraserAction->setChecked(false);
    lineAction->setChecked(false);
    rectAction->setChecked(false);
    circleAction->setChecked(false);
    arrowAction->setChecked(false);
    triangleAction->setChecked(false);
    selectAction->setChecked(false);
    vectorAction->setChecked(false);
    rotateAction->setChecked(false);
    placeImageAction->setChecked(false);
    cropAreaAction->setChecked(true);
    
    canvas->setTool(DrawingEngine::Tool::CropArea);
}

void MainWindow::onColorChanged()
{
    // 使用自定义颜色选择对话框
    ColorPickerDialog dialog(currentColor, this);
    dialog.setWindowTitle("选择颜色");

    // 如果用户点击了确定
    if (dialog.exec() == QDialog::Accepted) {
        QColor color = dialog.getSelectedColor();
        if (color.isValid()) {
            currentColor = color;
            canvas->setColor(currentColor);
            updateColorButtonStates();
        }
    }
}

void MainWindow::onBlackBackground()
{
    currentBackgroundColor = Qt::black;
    canvas->setBackgroundColor(currentBackgroundColor);

    // 如果当前颜色是黑色或接近黑色，自动切换为白色
    if (currentColor == Qt::black ||
        (currentColor.red() < 50 && currentColor.green() < 50 && currentColor.blue() < 50)) {
        currentColor = Qt::white;
        canvas->setColor(currentColor);
        updateColorButtonStates();
    }
}

void MainWindow::onWhiteBackground()
{
    currentBackgroundColor = Qt::white;
    canvas->setBackgroundColor(currentBackgroundColor);

    // 如果当前颜色是白色或接近白色，自动切换为黑色
    if (currentColor == Qt::white ||
        (currentColor.red() > 200 && currentColor.green() > 200 && currentColor.blue() > 200)) {
        currentColor = Qt::black;
        canvas->setColor(currentColor);
        updateColorButtonStates();
    }
}

void MainWindow::onLineWidthChanged(int width)
{
    canvas->setLineWidth(width);
}

void MainWindow::onClearCanvas()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "清空画布", "确定要清空画布吗？",
                                  QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        canvas->clearCanvas();
    }
}

void MainWindow::onImportImage()
{
    QString fileName = QFileDialog::getOpenFileName(this, "导入图片", "", 
                                                     "图片文件 (*.png *.jpg *.jpeg *.bmp *.gif)");
    if (!fileName.isEmpty()) {
        QImage image(fileName);
        if (!image.isNull()) {
            canvas->setImageToPlace(image);
        }
    }
}

void MainWindow::onCopySelection()
{
    canvas->copySelection();
}

void MainWindow::onPasteSelection()
{
    canvas->pasteSelection();
}

void MainWindow::onUndo()
{
    canvas->undo();
}

void MainWindow::onRedo()
{
    canvas->redo();
}

void MainWindow::onNewCanvas()
{
    QString name = QString("画布 %1").arg(canvasManager->getCanvasCount() + 1);
    int index = canvasManager->createCanvas(name);

    // 创建新的画布组件
    CanvasWidget* newCanvas = new CanvasWidget(this);
    newCanvas->setTool(DrawingEngine::Tool::Pen);
    newCanvas->setColor(currentColor);
    newCanvas->setBackgroundColor(currentBackgroundColor);

    // 添加到Tab控件
    canvasTabWidget->addTab(newCanvas, name);
    canvasTabWidget->setCurrentIndex(index);
    
    // 更新下拉框
    canvasComboBox->addItem(name, index);
    canvasComboBox->setCurrentIndex(index);
    
    // 连接画布管理器的信号
    connect(canvasManager, &CanvasManager::canvasAdded, this, [this](int idx) {
        canvasComboBox->addItem(canvasManager->getCanvasName(idx), idx);
    });
    
    connect(canvasManager, &CanvasManager::canvasRemoved, this, [this](int idx) {
        canvasComboBox->removeItem(idx);
    });
    
    connect(canvasManager, &CanvasManager::canvasRenamed, this, [this](int idx) {
        canvasComboBox->setItemText(idx, canvasManager->getCanvasName(idx));
    });
}

void MainWindow::onDeleteCanvas()
{
    int currentIndex = canvasTabWidget->currentIndex();
    if (currentIndex >= 0 && canvasManager->getCanvasCount() > 1) {
        canvasManager->deleteCanvas(currentIndex);
        canvasTabWidget->removeTab(currentIndex);
    }
}

void MainWindow::onCanvasSwitched(int index)
{
    if (index >= 0 && index < canvasTabWidget->count()) {
        canvasTabWidget->setCurrentIndex(index);
        canvasComboBox->setCurrentIndex(index);
        
        // 获取当前画布组件
        CanvasWidget* currentCanvas = qobject_cast<CanvasWidget*>(canvasTabWidget->widget(index));
        if (currentCanvas) {
            canvas = currentCanvas;
        }
    }
}

void MainWindow::onExportCanvas()
{
    int currentIndex = canvasTabWidget->currentIndex();
    if (currentIndex < 0) {
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this, "导出画布", 
        QString("%1.png").arg(canvasManager->getCanvasName(currentIndex)),
        "PNG 图片 (*.png);;JPEG 图片 (*.jpg *.jpeg);;BMP 图片 (*.bmp)");
    
    if (!fileName.isEmpty()) {
        QImage image = canvasManager->exportCanvas(currentIndex);
        if (image.save(fileName)) {
            QMessageBox::information(this, "导出成功", "画布已成功导出！");
        } else {
            QMessageBox::warning(this, "导出失败", "无法保存画布图片！");
        }
    }
}

void MainWindow::onExportAllCanvases()
{
    QString dir = QFileDialog::getExistingDirectory(this, "选择导出目录");
    if (dir.isEmpty()) {
        return;
    }
    
    int successCount = 0;
    for (int i = 0; i < canvasManager->getCanvasCount(); ++i) {
        QString fileName = QString("%1/%2.png").arg(dir, canvasManager->getCanvasName(i));
        QImage image = canvasManager->exportCanvas(i);
        if (image.save(fileName)) {
            successCount++;
        }
    }
    
    QMessageBox::information(this, "导出完成", 
        QString("成功导出 %1/%2 个画布").arg(successCount).arg(canvasManager->getCanvasCount()));
}

void MainWindow::onSetVectorLabel()
{
    bool ok;
    QString label = QInputDialog::getText(this, "设置矢量标签", 
                                          "请输入矢量标签（如 F, N, mg 等）:", 
                                          QLineEdit::Normal, "F", &ok);
    if (ok && !label.isEmpty()) {
        canvas->setVectorLabel(label);
    }
}

void MainWindow::onToggleVectorComponents()
{
    bool show = toggleVectorComponentsAction->isChecked();
    canvas->setShowVectorComponents(show);
}

void MainWindow::updateColorButtonStates()
{
    for (QAction* colorBtn : colorActions) {
        QColor btnColor = colorBtn->data().value<QColor>();
        colorBtn->setChecked(currentColor == btnColor);
    }
}

// ColorPickerDialog 实现
ColorPickerDialog::ColorPickerDialog(const QColor& initialColor, QWidget* parent)
    : QDialog(parent)
    , selectedColor(initialColor)
{
    setWindowTitle("选择颜色");
    setMinimumSize(400, 300);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // 当前颜色预览
    QLabel* previewLabel = new QLabel("当前颜色:", this);
    mainLayout->addWidget(previewLabel);

    QPushButton* previewButton = new QPushButton(this);
    previewButton->setFixedSize(100, 50);
    previewButton->setStyleSheet(QString("background-color: %1; border: 2px solid gray;")
                                    .arg(selectedColor.name()));
    previewButton->setEnabled(false);
    mainLayout->addWidget(previewButton);

    mainLayout->addSpacing(20);

    // 预设颜色网格
    QLabel* presetLabel = new QLabel("预设颜色:", this);
    mainLayout->addWidget(presetLabel);

    QGridLayout* colorGrid = new QGridLayout();

    // 常用颜色预设
    QList<QColor> presetColors = {
        Qt::white, Qt::black, Qt::red, Qt::green, Qt::blue,
        Qt::yellow, Qt::cyan, Qt::magenta, Qt::gray, Qt::darkGray,
        Qt::darkRed, Qt::darkGreen, Qt::darkBlue, Qt::darkYellow, Qt::darkCyan,
        Qt::darkMagenta, QColor(255, 128, 0), QColor(128, 0, 255),
        QColor(0, 128, 128), QColor(128, 128, 0)
    };

    int row = 0, col = 0;
    for (const QColor& color : presetColors) {
        QPushButton* colorBtn = new QPushButton(this);
        colorBtn->setFixedSize(40, 40);
        colorBtn->setStyleSheet(QString("background-color: %1; border: 2px solid gray;")
                                    .arg(color.name()));
        colorBtn->setProperty("color", color);

        connect(colorBtn, &QPushButton::clicked, this, [this, color, previewButton]() {
            selectedColor = color;
            previewButton->setStyleSheet(QString("background-color: %1; border: 2px solid gray;")
                                            .arg(selectedColor.name()));
        });

        colorGrid->addWidget(colorBtn, row, col);
        colorButtons.append(colorBtn);

        col++;
        if (col >= 5) {
            col = 0;
            row++;
        }
    }

    mainLayout->addLayout(colorGrid);

    mainLayout->addSpacing(20);

    // 自定义颜色按钮
    customColorButton = new QPushButton("自定义颜色...", this);
    connect(customColorButton, &QPushButton::clicked, this, &ColorPickerDialog::onCustomColorClicked);
    mainLayout->addWidget(customColorButton);

    mainLayout->addSpacing(20);

    // 确定和取消按钮
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    QPushButton* okButton = new QPushButton("确定", this);
    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
    buttonLayout->addWidget(okButton);

    QPushButton* cancelButton = new QPushButton("取消", this);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    buttonLayout->addWidget(cancelButton);

    mainLayout->addLayout(buttonLayout);
}

void ColorPickerDialog::onColorButtonClicked()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (btn) {
        selectedColor = btn->property("color").value<QColor>();
        accept();
    }
}

void ColorPickerDialog::onCustomColorClicked()
{
    QColorDialog dialog(selectedColor, this);
    dialog.setWindowTitle("自定义颜色");

    if (dialog.exec() == QDialog::Accepted) {
        QColor color = dialog.selectedColor();
        if (color.isValid()) {
            selectedColor = color;
            accept();
        }
    }
}