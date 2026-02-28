#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QToolBar>
#include <QAction>
#include <QColorDialog>
#include <QSpinBox>
#include <QTabWidget>
#include <QComboBox>
#include <QDialog>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include "canvaswidget.h"
#include "canvasmanager.h"

// 自定义颜色选择对话框
class ColorPickerDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ColorPickerDialog(const QColor& initialColor, QWidget* parent = nullptr);
    QColor getSelectedColor() const { return selectedColor; }

private slots:
    void onColorButtonClicked();
    void onCustomColorClicked();

private:
    void setupColorGrid();
    QColor selectedColor;
    QPushButton* customColorButton;
    QList<QPushButton*> colorButtons;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 工具槽函数
    void onPenTool();
    void onEraserTool();
    void onLineTool();
    void onRectTool();
    void onCircleTool();
    void onArrowTool();
    void onTriangleTool();
    void onSelectTool();
    void onVectorTool();
    void onRotateTool();
    void onPlaceImageTool();
    void onCropAreaTool();

    // 颜色槽函数
    void onColorChanged();
    void onBlackBackground();
    void onWhiteBackground();
    
    // 线宽槽函数
    void onLineWidthChanged(int width);
    
    // 操作槽函数
    void onClearCanvas();
    void onImportImage();
    void onCopySelection();
    void onPasteSelection();
    void onUndo();
    void onRedo();
    
    // 矢量工具槽函数
    void onSetVectorLabel();
    void onToggleVectorComponents();
    
    // 画布管理槽函数
    void onNewCanvas();
    void onDeleteCanvas();
    void onCanvasSwitched(int index);
    void onExportCanvas();
    void onExportAllCanvases();
    
    // 颜色管理
    void updateColorButtonStates();

private:
    void createActions();
    void createToolBar();
    void createMenuBar();

private:
    // 画布组件
    CanvasWidget* canvas;

    // 工具栏
    QToolBar* toolBar;

    // 背景颜色跟踪
    QColor currentBackgroundColor;
    
    // 动作
    QAction* penAction;
    QAction* eraserAction;
    QAction* lineAction;
    QAction* rectAction;
    QAction* circleAction;
    QAction* arrowAction;
    QAction* triangleAction;
    QAction* selectAction;
    QAction* vectorAction;
    QAction* rotateAction;
    QAction* placeImageAction;
    QAction* cropAreaAction;
    QAction* colorAction;
    QAction* blackBackgroundAction;
    QAction* whiteBackgroundAction;
    QAction* clearAction;
    QAction* importImageAction;
    QAction* copyAction;
    QAction* pasteAction;
    QAction* undoAction;
    QAction* redoAction;
    QAction* setVectorLabelAction;
    QAction* toggleVectorComponentsAction;
    
    // 画布管理动作
    QAction* newCanvasAction;
    QAction* deleteCanvasAction;
    QAction* exportCanvasAction;
    QAction* exportAllCanvasesAction;
    
    // 线宽控件
    QSpinBox* lineWidthSpinBox;
    
    // 当前颜色
    QColor currentColor;
    
    // 颜色按钮
    QList<QAction*> colorActions;
    
    // 画布管理器
    CanvasManager* canvasManager;
    
    // 画布切换UI
    QTabWidget* canvasTabWidget;
    QComboBox* canvasComboBox;
};

#endif // MAINWINDOW_H