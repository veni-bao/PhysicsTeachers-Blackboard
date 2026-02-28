#include "transformselectionmanager.h"
#include <QRectF>
#include <QDebug>

TransformSelectionManager::TransformSelectionManager()
    : selectionMode(SelectionMode::None)
    , currentOperation(TransformOperation::None)
    , rotateThreshold(10.0)    // 10像素阈值
    , scaleFactor(1.0)
{
}

TransformSelectionManager::~TransformSelectionManager() = default;

void TransformSelectionManager::setSelectionMode(SelectionMode mode) {
    selectionMode = mode;
}

TransformSelectionManager::SelectionMode TransformSelectionManager::getSelectionMode() const {
    return selectionMode;
}

void TransformSelectionManager::setSelectionRect(const QRectF& rect) {
    selectionRect = rect;
}

QRectF TransformSelectionManager::getSelectionRect() const {
    return selectionRect;
}

void TransformSelectionManager::selectObject(DrawablePtr object) {
    if (object && !selectedObjects.contains(object)) {
        selectedObjects.append(object);
        object->setSelected(true);
        qDebug() << "Selected object:" << object->typeString();
    }
}

void TransformSelectionManager::deselectObject(DrawablePtr object) {
    if (selectedObjects.removeOne(object)) {
        object->setSelected(false);
    }
}

void TransformSelectionManager::deselectAll() {
    for (DrawablePtr obj : selectedObjects) {
        obj->setSelected(false);
    }
    selectedObjects.clear();
}

void TransformSelectionManager::selectObjectsInRect(const QRectF& rect, const QList<DrawablePtr>& allObjects) {
    deselectAll();
    
    qDebug() << "Selecting objects in rect:" << rect;
    qDebug() << "Total objects:" << allObjects.size();
    
    for (DrawablePtr obj : allObjects) {
        QRectF objRect = obj->boundingRect();
        qDebug() << "Object:" << obj->typeString() << "Rect:" << objRect << "Intersects:" << rect.intersects(objRect);
        
        if (rect.intersects(objRect)) {
            selectObject(obj);
        }
    }
    
    qDebug() << "Selected" << selectedObjects.size() << "objects";
    
    if (!selectedObjects.isEmpty()) {
        selectionMode = SelectionMode::Selected;
    }
}

QList<DrawablePtr> TransformSelectionManager::getSelectedObjects() const {
    return selectedObjects;
}

bool TransformSelectionManager::hasSelection() const {
    return !selectedObjects.isEmpty();
}

void TransformSelectionManager::startTransform(const QPointF& point, TransformOperation operation) {
    transformStartPoint = point;
    transformCurrentPoint = point;
    currentOperation = operation;
    selectionMode = SelectionMode::Transforming;
    scaleFactor = 1.0; // 重置缩放因子
}

void TransformSelectionManager::updateTransform(const QPointF& point)
{
    if (currentOperation == TransformOperation::None) {
        return;
    }
    
    transformCurrentPoint = point;
    
    if (currentOperation == TransformOperation::Move) {
        QPointF delta = transformCurrentPoint - transformStartPoint;
        moveSelection(delta);
        transformStartPoint = transformCurrentPoint;
    } else if (currentOperation == TransformOperation::Rotate) {
        QPointF center = getCombinedCenter();
        
        // 计算鼠标移动距离
        qreal distance = QLineF(transformStartPoint, point).length();
        
        // 如果移动距离小于阈值，只旋转不缩放
        if (distance < rotateThreshold) {
            // 只旋转
            qreal startAngle = std::atan2(transformStartPoint.y() - center.y(),
                                          transformStartPoint.x() - center.x());
            qreal currentAngle = std::atan2(transformCurrentPoint.y() - center.y(),
                                            transformCurrentPoint.x() - center.x());
            qreal deltaAngle = currentAngle - startAngle;
            
            rotateSelection(deltaAngle, center);
            transformStartPoint = transformCurrentPoint;
        } else {
            // 根据移动方向决定缩放
            qreal startDistance = QLineF(center, transformStartPoint).length();
            qreal currentDistance = QLineF(center, transformCurrentPoint).length();
            
            // 计算缩放因子
            qreal newScaleFactor = currentDistance / startDistance;
            
            // 限制缩放范围
            newScaleFactor = qMax(0.1, qMin(3.0, newScaleFactor));
            
            // 应用缩放
            if (std::abs(newScaleFactor - scaleFactor) > 0.01) {
                scaleFactor = newScaleFactor;
                scaleSelection(scaleFactor, center);
            }
            
            // 同时也旋转
            qreal startAngle = std::atan2(transformStartPoint.y() - center.y(),
                                          transformStartPoint.x() - center.x());
            qreal currentAngle = std::atan2(transformCurrentPoint.y() - center.y(),
                                            transformCurrentPoint.x() - center.x());
            qreal deltaAngle = currentAngle - startAngle;
            
            rotateSelection(deltaAngle, center);
            transformStartPoint = transformCurrentPoint;
        }
    }
}

void TransformSelectionManager::endTransform() {
    currentOperation = TransformOperation::None;
    if (!selectedObjects.isEmpty()) {
        selectionMode = SelectionMode::Selected;
    } else {
        selectionMode = SelectionMode::None;
    }
}

void TransformSelectionManager::moveSelection(const QPointF& delta) {
    for (DrawablePtr obj : selectedObjects) {
        obj->move(delta);
        
        // 如果是矢量且绑定到图形，更新附着点
        VectorPtr vector = std::dynamic_pointer_cast<Vector>(obj);
        if (vector && vector->isAttachedToShape) {
            vector->updateAttachment(delta);
        }
    }
}

void TransformSelectionManager::rotateSelection(qreal angle, const QPointF& center)

{

    QPointF combinedCenter = getCombinedCenter();

    

    for (DrawablePtr obj : selectedObjects) {

        // 使用 rotateAroundPoint 方法进行公转，不改变对象自身的旋转角度

        ShapePtr shape = std::dynamic_pointer_cast<Shape>(obj);

        if (shape) {

            shape->rotateAroundPoint(angle, combinedCenter, shape->position());

        }

        

        // 如果是矢量且绑定到图形，更新附着点

        VectorPtr vector = std::dynamic_pointer_cast<Vector>(obj);

        if (vector && vector->isAttachedToShape && vector->attachedShape) {

            QPointF shapeCenter = vector->attachedShape->position();

            // 保持矢量相对于图形的位置

            QPointF relativePos = vector->position() - shapeCenter;

            QTransform t;

            t.translate(shapeCenter.x(), shapeCenter.y());

            t.rotate(qRadiansToDegrees(angle));

            t.translate(-shapeCenter.x(), -shapeCenter.y());

            QPointF newPos = t.map(vector->position());

            QPointF delta = newPos - vector->position();

            vector->move(delta);

        }

    }

}

void TransformSelectionManager::scaleSelection(qreal scale, const QPointF& center) {
    for (DrawablePtr obj : selectedObjects) {
        obj->scale(scale, center);
    }
}

TransformOperation TransformSelectionManager::getTransformOperation() const {
    return currentOperation;
}

bool TransformSelectionManager::isPointInSelection(const QPointF& point) const {
    return selectionRect.contains(point);
}

DrawablePtr TransformSelectionManager::findObjectAtPoint(const QPointF& point, const QList<DrawablePtr>& allObjects) {
    // 从后往前查找（后绘制的在上面）
    for (int i = allObjects.size() - 1; i >= 0; --i) {
        if (allObjects[i]->contains(point)) {
            return allObjects[i];
        }
    }
    return nullptr;
}

int TransformSelectionManager::findControlPointAt(const QPointF& point, const QList<DrawablePtr>& objects) {
    const qreal controlPointRadius = 8.0; // 控制点半径
    
    for (int i = 0; i < objects.size(); ++i) {
        QList<QPointF> controlPoints = objects[i]->getControlPoints();
        for (int j = 0; j < controlPoints.size(); ++j) {
            QPointF diff = controlPoints[j] - point;
            if (diff.x() * diff.x() + diff.y() * diff.y() < controlPointRadius * controlPointRadius) {
                return j; // 返回控制点索引
            }
        }
    }
    return -1; // 没有找到控制点
}

QRectF TransformSelectionManager::getCombinedBoundingRect() const {
    if (selectedObjects.isEmpty()) {
        return QRectF();
    }
    
    QRectF combined = selectedObjects[0]->boundingRect();
    for (int i = 1; i < selectedObjects.size(); ++i) {
        combined = combined.united(selectedObjects[i]->boundingRect());
    }
    return combined;
}

QPointF TransformSelectionManager::getCombinedCenter() const

{

    if (selectedObjects.isEmpty()) {

        return QPointF();

    }

    

    // 使用改进的启发式算法计算旋转中心

    // 如果只有一个对象，使用其中心

    if (selectedObjects.size() == 1) {

        return selectedObjects[0]->position();

    }

    

    // 计算所有对象的几何中心（重心）

    QPointF geometricCenter;

    for (DrawablePtr obj : selectedObjects) {

        geometricCenter += obj->position();

    }

    geometricCenter /= selectedObjects.size();

    

    // 计算所有对象的边界矩形的中心

    QRectF combinedBounds = getCombinedBoundingRect();

    QPointF boundsCenter = combinedBounds.center();

    

    // 检查是否有大对象（面积超过阈值）

    QList<DrawablePtr> largeObjects;

    qreal totalArea = 0;

    qreal largeAreaThreshold = 0;

    

    // 计算总面积和阈值

    for (DrawablePtr obj : selectedObjects) {

        QRectF objBounds = obj->boundingRect();

        qreal area = objBounds.width() * objBounds.height();

        totalArea += area;

    }

    largeAreaThreshold = totalArea / selectedObjects.size() * 2.0; // 阈值为平均面积的2倍

    

    // 识别大对象

    for (DrawablePtr obj : selectedObjects) {

        QRectF objBounds = obj->boundingRect();

        qreal area = objBounds.width() * objBounds.height();

        if (area > largeAreaThreshold) {

            largeObjects.append(obj);

        }

    }

    

    // 如果有显著大的对象，使用其中心

    if (!largeObjects.isEmpty()) {

        // 计算大对象的组合中心

        QPointF largeObjectsCenter;

        for (DrawablePtr obj : largeObjects) {

            largeObjectsCenter += obj->position();

        }

        largeObjectsCenter /= largeObjects.size();

        return largeObjectsCenter;

    }

    

    // 检查是否有图像/矩形/圆形（主要图形）

    QList<DrawablePtr> primaryShapes;

    QList<DrawablePtr> secondaryShapes;

    

    for (DrawablePtr obj : selectedObjects) {

        QString type = obj->typeString();

        if (type == "Image" || type == "Rect" || type == "Circle") {

            primaryShapes.append(obj);

        } else {

            secondaryShapes.append(obj);

        }

    }

    

    // 如果有主要图形，使用其中心

    if (!primaryShapes.isEmpty()) {

        QPointF primaryCenter;

        for (DrawablePtr obj : primaryShapes) {

            primaryCenter += obj->position();

        }

        primaryCenter /= primaryShapes.size();

        return primaryCenter;

    }

    

    // 如果只有次要图形（直线、箭头、矢量等），使用几何中心

    

        return geometricCenter;

    

    }

    

    

    

    QPointF TransformSelectionManager::getTransformStartPoint() const

    

    {

    

        return transformStartPoint;

    

    }

void TransformSelectionManager::clearSelection() {
    deselectAll();
    selectionMode = SelectionMode::None;
    selectionRect = QRectF();
}

void TransformSelectionManager::setVectorStartPoint(const QPointF& point) {
    vectorStartPoint = point;
}

QPointF TransformSelectionManager::getVectorStartPoint() const {
    return vectorStartPoint;
}

void TransformSelectionManager::setVectorEndPoint(const QPointF& point) {
    vectorEndPoint = point;
}

QPointF TransformSelectionManager::getVectorEndPoint() const {
    return vectorEndPoint;
}

bool TransformSelectionManager::canDrawVectorAt(const QPointF& point, const QList<ShapePtr>& shapes) {
    return findShapeAtPoint(point, shapes) != nullptr;
}

ShapePtr TransformSelectionManager::findShapeAtPoint(const QPointF& point, const QList<ShapePtr>& shapes) {
    // 从后往前查找（后绘制的在上面）
    for (int i = shapes.size() - 1; i >= 0; --i) {
        if (shapes[i]->contains(point)) {
            return shapes[i];
        }
    }
    return nullptr;
}

void TransformSelectionManager::setCurrentTargetShape(ShapePtr shape) {
    currentTargetShape = shape;
}

ShapePtr TransformSelectionManager::getCurrentTargetShape() const {
    return currentTargetShape;
}