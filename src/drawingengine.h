#ifndef DRAWINGENGINE_H
#define DRAWINGENGINE_H

#include <QPen>
#include <QPainterPath>
#include "shapes.h"

// 绘图引擎
class DrawingEngine
{
public:
    enum class Tool {
        Pen,
        Eraser,
        Line,
        Rect,
        Circle,
        Arrow,
        Triangle,
        Select,
        Vector,
        Rotate,
        PlaceImage,
        CropArea
    };
    
    DrawingEngine();
    ~DrawingEngine();
    
    // 工具设置
    void setTool(Tool tool);
    Tool getTool() const;
    
    void setColor(const QColor& color);
    QColor getColor() const;
    
    void setLineWidth(int width);
    int getLineWidth() const;
    
    // 当前绘制状态
    void startDrawing(const QPointF& point);
    void continueDrawing(const QPointF& point);
    void endDrawing();
    
    // 获取当前绘制的笔画或图形
    StrokePtr getCurrentStroke() const;
    ShapePtr getCurrentShape() const;
    VectorPtr getCurrentVector() const;
    
    // 是否正在绘制
    bool isDrawing() const;
    
    // 三角形绘制状态（需要三个点）
    int getTrianglePointCount() const;
    void addTrianglePoint(const QPointF& point);
    QList<QPointF> getTrianglePoints() const;
    void clearTrianglePoints();
    
    // 矢量绘制
    void setVectorLabel(const QString& label);
    QString getVectorLabel() const;
    void setShowVectorComponents(bool show);
    bool getShowVectorComponents() const;
    
    // 图片放置
    void setImageToPlace(const QImage& image);
    QImage getImageToPlace() const;
    void setImagePlacementRect(const QRectF& rect);
    QRectF getImagePlacementRect() const;
    
    // 区域截取
    void setCropRect(const QRectF& rect);
    QRectF getCropRect() const;
    
private:
    Tool currentTool;
    QColor currentColor;
    int lineWidth;
    bool drawing;
    
    // 当前绘制的数据
    StrokePtr currentStroke;
    ShapePtr currentShape;
    VectorPtr currentVector;
    QPointF startPoint;
    QList<QPointF> trianglePoints;  // 用于三角形绘制
    
    // 矢量设置
    QString vectorLabel;
    bool showVectorComponents;
    
    // 图片放置
    QImage imageToPlace;
    QRectF imagePlacementRect;
    
    // 区域截取
    QRectF cropRect;
};

#endif // DRAWINGENGINE_H