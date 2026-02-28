#ifndef LAYERMANAGER_H
#define LAYERMANAGER_H

#include <QImage>
#include <QColor>
#include <QRect>
#include "shapes.h"
#include "undomanager.h"

// 图层管理器
class LayerManager
{
public:
    LayerManager();
    ~LayerManager();
    
    // 背景管理
    void setBackgroundColor(const QColor& color);
    QColor getBackgroundColor() const;
    
    void setBackgroundImage(const QImage& image);
    QImage getBackgroundImage() const;
    bool hasBackgroundImage() const;
    
    // 绘图层管理
    void addStroke(StrokePtr stroke);
    void addShape(ShapePtr shape);
    void addVector(VectorPtr vector);
    void clearDrawing();
    
    const QList<StrokePtr>& getStrokes() const { return strokes; }
    const QList<ShapePtr>& getShapes() const { return shapes; }
    const QList<VectorPtr>& getVectors() const { return vectors; }
    
    // 获取所有可绘制对象
    QList<DrawablePtr> getAllDrawables() const;
    QList<ShapePtr> getAllShapes() const; // 包括普通图形和矢量
    
    // 获取指定区域的图像（用于复制）
    QImage getRegionImage(const QRect& region, const QSize& canvasSize) const;
    
    // 在指定位置粘贴图像
    ShapePtr pasteImage(const QImage& image, const QPoint& position);
    
    // 获取背景图片的实际显示位置和大小
    QRect getBackgroundImageDisplayRect(const QSize& canvasSize) const;
    
    // 橡皮擦功能：删除与路径相交的笔画和图形
    void eraseWithStroke(StrokePtr eraserStroke);
    
    // 删除指定的可绘制对象
    void removeDrawable(DrawablePtr drawable);
    
    // 清空所有内容
    void clearAll();
    
    // 撤销/重做管理
    void setUndoManager(UndoManager* manager) { undoManager = manager; }
    UndoManager* getUndoManager() const { return undoManager; }
    
    // 不记录操作的辅助方法（用于撤销/重做）
    void addStrokeWithoutRecording(StrokePtr stroke);
    void addShapeWithoutRecording(ShapePtr shape);
    void addVectorWithoutRecording(VectorPtr vector);
    void clearDrawingWithoutRecording();
    
private:
    QColor backgroundColor;
    QImage backgroundImage;
    QList<StrokePtr> strokes;
    QList<ShapePtr> shapes;
    QList<VectorPtr> vectors;
    UndoManager* undoManager;
};

#endif // LAYERMANAGER_H