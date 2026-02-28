#ifndef TRANSFORMSELECTIONMANAGER_H
#define TRANSFORMSELECTIONMANAGER_H

#include <QRect>
#include <QPointF>
#include <QList>
#include "shapes.h"

// 变换操作类型
enum class TransformOperation {
    None,
    Move,
    Rotate,
    Resize
};

// 选择管理器 - 支持对象选择、旋转、平移
class TransformSelectionManager
{
public:
    enum class SelectionMode {
        None,
        Selecting,      // 正在选择
        Selected,       // 已选中
        Transforming    // 正在变换
    };
    
    TransformSelectionManager();
    ~TransformSelectionManager();
    
    // 选择模式
    void setSelectionMode(SelectionMode mode);
    SelectionMode getSelectionMode() const;
    
    // 选择区域
    void setSelectionRect(const QRectF& rect);
    QRectF getSelectionRect() const;
    
    // 选中的对象
    void selectObject(DrawablePtr object);
    void deselectObject(DrawablePtr object);
    void deselectAll();
    void selectObjectsInRect(const QRectF& rect, const QList<DrawablePtr>& allObjects);
    
    QList<DrawablePtr> getSelectedObjects() const;
    bool hasSelection() const;
    
    // 变换操作
    void startTransform(const QPointF& point, TransformOperation operation);
    void updateTransform(const QPointF& point);
    void endTransform();
    
    // 移动选中的对象
    void moveSelection(const QPointF& delta);
    
    // 旋转选中的对象
    void rotateSelection(qreal angle, const QPointF& center);
    
    // 缩放选中的对象
    void scaleSelection(qreal scale, const QPointF& center);
    
    // 获取变换操作
    TransformOperation getTransformOperation() const;
    
    // 检查点是否在选择区域内
    bool isPointInSelection(const QPointF& point) const;
    
    // 检查点是否在某个对象上
    DrawablePtr findObjectAtPoint(const QPointF& point, const QList<DrawablePtr>& allObjects);
    
    // 检查点是否在控制点上
    int findControlPointAt(const QPointF& point, const QList<DrawablePtr>& objects);
    
    // 获取组合边界
    QRectF getCombinedBoundingRect() const;
    
    // 获取组合中心
    QPointF getCombinedCenter() const;
    
    // 获取变换起始点
    QPointF getTransformStartPoint() const;
    
    // 清除选择
    void clearSelection();
    
    // 矢量绘制支持
    void setVectorStartPoint(const QPointF& point);
    QPointF getVectorStartPoint() const;
    void setVectorEndPoint(const QPointF& point);
    QPointF getVectorEndPoint() const;
    
    // 检查是否可以绘制矢量（在图形上）
    bool canDrawVectorAt(const QPointF& point, const QList<ShapePtr>& shapes);
    ShapePtr findShapeAtPoint(const QPointF& point, const QList<ShapePtr>& shapes);
    
    // 矢量目标图形管理
    void setCurrentTargetShape(ShapePtr shape);
    ShapePtr getCurrentTargetShape() const;
    
private:
    SelectionMode selectionMode;
    QRectF selectionRect;
    QList<DrawablePtr> selectedObjects;
    
    // 变换状态
    TransformOperation currentOperation;
    QPointF transformStartPoint;
    QPointF transformCurrentPoint;
    
    // 旋转缩放参数
    qreal rotateThreshold;    // 旋转阈值（像素）
    qreal scaleFactor;        // 缩放因子
    
    // 矢量绘制状态
    QPointF vectorStartPoint;
    QPointF vectorEndPoint;
    ShapePtr currentTargetShape;  // 当前矢量绑定的图形
};

#endif // TRANSFORMSELECTIONMANAGER_H