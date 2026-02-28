#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QImage>
#include <QPoint>
#include "drawingengine.h"
#include "layermanager.h"
#include "transformselectionmanager.h"
#include "undomanager.h"

class CanvasWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget *parent = nullptr);
    ~CanvasWidget();

    // 工具设置
    void setTool(DrawingEngine::Tool tool);
    void setColor(const QColor& color);
    void setLineWidth(int width);
    
    // 背景设置
    void setBackgroundColor(const QColor& color);
    void setBackgroundImage(const QString& imagePath);
    
    // 操作
    void clearCanvas();
    void copySelection();
    void pasteSelection();
    
    // 新功能：旋转选中的对象
    void rotateSelection(qreal angle);
    
    // 新功能：矢量设置
    void setVectorLabel(const QString& label);
    void setShowVectorComponents(bool show);
    
    // 图片放置
    void setImageToPlace(const QImage& image);
    
    // 区域截取
    QImage cropArea(const QRectF& rect);
    
    // 撤销/重做
    void undo();
    void redo();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    // 渲染函数
    void renderBackground(QPainter& painter);
    void renderDrawing(QPainter& painter);
    void renderSelection(QPainter& painter);
    void renderCurrentDrawing(QPainter& painter);
    
    // 更新画布缓存
    void updateCanvasCache();
    
    // 坐标转换辅助方法
    QPointF screenToCanvas(const QPoint& screenPos) const;
    QPoint canvasToScreen(const QPointF& canvasPos) const;
    
private:
    DrawingEngine drawingEngine;
    LayerManager layerManager;
    TransformSelectionManager transformSelectionManager;
    
    // 画布缓存
    QImage canvasCache;
    bool cacheValid;
    
    // 选择起点
    QPoint selectionStart;
    
    // 视图变换
    qreal zoomLevel = 1.0;
    QPointF panOffset = QPointF(0, 0);
    bool isPanning = false;
    QPoint lastPanPos;
    
    // 图片放置
    bool isPlacingImage = false;
    QPointF imagePlacementStart;
};

#endif // CANVASWIDGET_H