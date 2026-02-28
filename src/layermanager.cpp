#include "layermanager.h"
#include <QPainter>

LayerManager::LayerManager()
    : backgroundColor(Qt::black)
    , undoManager(nullptr)
{
}

LayerManager::~LayerManager()
{
}

void LayerManager::setBackgroundColor(const QColor& color)
{
    backgroundColor = color;
}

QColor LayerManager::getBackgroundColor() const
{
    return backgroundColor;
}

void LayerManager::setBackgroundImage(const QImage& image)
{
    backgroundImage = image;
}

QImage LayerManager::getBackgroundImage() const
{
    return backgroundImage;
}

bool LayerManager::hasBackgroundImage() const
{
    return !backgroundImage.isNull();
}

void LayerManager::addStroke(StrokePtr stroke)
{
    strokes.append(stroke);
    if (undoManager) {
        undoManager->recordAddStroke(stroke);
    }
}

void LayerManager::addShape(ShapePtr shape)
{
    shapes.append(shape);
    if (undoManager) {
        undoManager->recordAddShape(shape);
    }
}

void LayerManager::addVector(VectorPtr vector)
{
    vectors.append(vector);
    if (undoManager) {
        undoManager->recordAddVector(vector);
    }
}

void LayerManager::clearDrawing()
{
    QList<DrawablePtr> allObjects = getAllDrawables();
    strokes.clear();
    shapes.clear();
    vectors.clear();
    
    if (undoManager && !allObjects.isEmpty()) {
        undoManager->recordClearCanvas(allObjects);
    }
}

QList<DrawablePtr> LayerManager::getAllDrawables() const
{
    QList<DrawablePtr> all;
    for (const auto& stroke : strokes) {
        all.append(std::static_pointer_cast<Drawable>(stroke));
    }
    for (const auto& shape : shapes) {
        all.append(std::static_pointer_cast<Drawable>(shape));
    }
    for (const auto& vector : vectors) {
        all.append(std::static_pointer_cast<Drawable>(vector));
    }
    return all;
}

QList<ShapePtr> LayerManager::getAllShapes() const
{
    QList<ShapePtr> all;
    all.append(shapes);
    for (const auto& vector : vectors) {
        all.append(std::static_pointer_cast<Shape>(vector));
    }
    return all;
}

QImage LayerManager::getRegionImage(const QRect& region, const QSize& canvasSize) const
{
    // 创建目标图像
    QImage resultImage(region.size(), QImage::Format_ARGB32);
    resultImage.fill(Qt::transparent);
    
    QPainter painter(&resultImage);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 绘制背景（如果有图片背景）
    if (hasBackgroundImage()) {
        // 获取背景图片的实际显示位置和大小
        QRect bgDisplayRect = getBackgroundImageDisplayRect(canvasSize);
        
        // 计算选择区域与背景图片显示区域的交集
        QRect intersectedRect = region.intersected(bgDisplayRect);
        
        if (!intersectedRect.isEmpty()) {
            // 计算在结果图像中的目标位置
            QRect targetRect = intersectedRect.translated(-region.topLeft());
            
            // 计算在原始背景图片中的源位置
            QImage scaledImage = backgroundImage.scaled(canvasSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            QRect sourceRect = intersectedRect.translated(-bgDisplayRect.topLeft());
            
            painter.drawImage(targetRect, scaledImage, sourceRect);
        }
    } else {
        // 绘制纯色背景
        painter.fillRect(resultImage.rect(), backgroundColor);
    }
    
    // 绘制笔画
    for (const auto& stroke : strokes) {
        // 检查笔画是否在选择区域内
        if (stroke->path.boundingRect().intersects(region)) {
            // 创建临时路径
            QPainterPath tempPath = stroke->path;
            tempPath.translate(-region.topLeft());
            
            Stroke tempStroke = *stroke;
            tempStroke.path = tempPath;
            tempStroke.draw(painter);
        }
    }
    
    // 绘制图形
    for (const auto& shape : shapes) {
        // 检查图形是否在选择区域内
        bool intersects = false;
        switch (shape->type) {
        case ShapeType::Line:
        case ShapeType::Arrow:
            intersects = region.intersects(QRect(shape->line.p1().toPoint(), shape->line.p2().toPoint()).normalized());
            break;
        case ShapeType::Rect:
            intersects = region.intersects(shape->bounds.toRect());
            break;
        case ShapeType::Circle:
            intersects = region.intersects(QRectF(shape->center.x() - shape->radius,
                                                  shape->center.y() - shape->radius,
                                                  shape->radius * 2,
                                                  shape->radius * 2).toRect());
            break;
        case ShapeType::Triangle:
            if (shape->trianglePoints.size() == 3) {
                QPolygonF triangle(shape->trianglePoints);
                intersects = region.intersects(triangle.boundingRect().toRect());
            }
            break;
        case ShapeType::Image:
            intersects = region.intersects(shape->bounds.toRect());
            break;
        }
        
        if (intersects) {
            Shape tempShape = *shape;
            tempShape.move(-region.topLeft());
            tempShape.draw(painter);
        }
    }
    
    // 绘制矢量
    for (const auto& vector : vectors) {
        if (vector->boundingRect().intersects(region)) {
            Vector tempVector = *vector;
            tempVector.move(-region.topLeft());
            tempVector.draw(painter);
        }
    }
    
    painter.end();
    
    return resultImage;
}

ShapePtr LayerManager::pasteImage(const QImage& image, const QPoint& position)
{
    // 创建一个 ImageShape 来存储粘贴的图像
    ShapePtr imageShape = std::make_shared<Shape>(ShapeType::Image);
    imageShape->image = image;
    imageShape->bounds = QRectF(position, image.size());
    imageShape->setPen(QPen(Qt::NoPen));
    
    // 添加到图形列表
    shapes.append(imageShape);
    
    return imageShape;
}

QRect LayerManager::getBackgroundImageDisplayRect(const QSize& canvasSize) const
{
    if (backgroundImage.isNull()) {
        return QRect();
    }
    
    // 缩放图片以适应画布
    QImage scaledImage = backgroundImage.scaled(canvasSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    
    // 居中显示
    QPoint pos((canvasSize.width() - scaledImage.width()) / 2, 
               (canvasSize.height() - scaledImage.height()) / 2);
    
    return QRect(pos, scaledImage.size());
}

void LayerManager::clearAll()
{
    strokes.clear();
    shapes.clear();
    vectors.clear();
    backgroundImage = QImage();
    backgroundColor = Qt::black;
}

void LayerManager::eraseWithStroke(StrokePtr eraserStroke)
{
    // 获取橡皮擦的路径
    QPainterPath eraserPath = eraserStroke->path;
    qreal eraserWidth = eraserStroke->pen().widthF() / 2.0;
    
    // 创建橡皮擦的扩展路径（考虑线宽）
    QPainterPath eraserStrokedPath = eraserPath;
    QPainterPathStroker stroker;
    stroker.setWidth(eraserStroke->pen().widthF());
    stroker.setCapStyle(Qt::RoundCap);
    stroker.setJoinStyle(Qt::RoundJoin);
    eraserStrokedPath = stroker.createStroke(eraserPath);
    eraserStrokedPath = eraserStrokedPath.united(eraserPath);
    
    // 检查并删除被擦除的笔画
    QList<StrokePtr> remainingStrokes;
    for (const auto& stroke : strokes) {
        if (!stroke->isEraser) {
            // 检查笔画是否与橡皮擦相交
            QPainterPath strokeBoundingPath = stroke->path;
            QPainterPathStroker strokeStroker;
            strokeStroker.setWidth(stroke->pen().widthF());
            strokeStroker.setCapStyle(Qt::RoundCap);
            strokeStroker.setJoinStyle(Qt::RoundJoin);
            QPainterPath strokeStrokedPath = strokeStroker.createStroke(stroke->path);
            strokeStrokedPath = strokeStrokedPath.united(stroke->path);
            
            if (strokeStrokedPath.intersects(eraserStrokedPath)) {
                // 笔画被擦除，不添加到剩余列表
                // 注意：这里简化实现，直接删除整个笔画
                // 更精确的实现应该分割笔画
            } else {
                // 笔画未被擦除，保留
                remainingStrokes.append(stroke);
            }
        }
    }
    strokes = remainingStrokes;
    
    // 检查并删除被擦除的图形
    QList<ShapePtr> remainingShapes;
    for (const auto& shape : shapes) {
        bool shapeErased = false;
        
        switch (shape->type) {
        case ShapeType::Line: {
            // 检查直线是否与橡皮擦相交
            QPainterPath linePath;
            linePath.moveTo(shape->line.p1());
            linePath.lineTo(shape->line.p2());
            QPainterPathStroker lineStroker;
            lineStroker.setWidth(shape->pen().widthF());
            lineStroker.setCapStyle(Qt::RoundCap);
            QPainterPath lineStrokedPath = lineStroker.createStroke(linePath);
            lineStrokedPath = lineStrokedPath.united(linePath);
            
            if (lineStrokedPath.intersects(eraserStrokedPath)) {
                shapeErased = true;
            }
            break;
        }
        case ShapeType::Rect: {
            // 检查矩形是否与橡皮擦相交
            if (eraserStrokedPath.intersects(shape->bounds)) {
                shapeErased = true;
            }
            break;
        }
        case ShapeType::Circle: {
            // 检查圆形是否与橡皮擦相交
            QRectF circleRect(shape->center.x() - shape->radius,
                              shape->center.y() - shape->radius,
                              shape->radius * 2,
                              shape->radius * 2);
            if (eraserStrokedPath.intersects(circleRect)) {
                shapeErased = true;
            }
            break;
        }
        case ShapeType::Arrow: {
            // 检查箭头是否与橡皮擦相交
            QPainterPath arrowPath;
            arrowPath.moveTo(shape->line.p1());
            arrowPath.lineTo(shape->line.p2());
            
            // 箭头头部
            double angle = std::atan2(shape->line.dy(), shape->line.dx());
            double arrowSize = 15;
            QPointF arrowP1 = shape->line.p2() - QPointF(std::cos(angle - M_PI / 6) * arrowSize,
                                                        std::sin(angle - M_PI / 6) * arrowSize);
            QPointF arrowP2 = shape->line.p2() - QPointF(std::cos(angle + M_PI / 6) * arrowSize,
                                                        std::sin(angle + M_PI / 6) * arrowSize);
            QPolygonF arrowHead;
            arrowHead << shape->line.p2() << arrowP1 << arrowP2;
            arrowPath.addPolygon(arrowHead);
            
            QPainterPathStroker arrowStroker;
            arrowStroker.setWidth(shape->pen().widthF());
            arrowStroker.setCapStyle(Qt::RoundCap);
            QPainterPath arrowStrokedPath = arrowStroker.createStroke(arrowPath);
            arrowStrokedPath = arrowStrokedPath.united(arrowPath);
            
            if (arrowStrokedPath.intersects(eraserStrokedPath)) {
                shapeErased = true;
            }
            break;
        }
        case ShapeType::Image: {
            // 检查图像是否与橡皮擦相交
            if (eraserStrokedPath.intersects(shape->bounds)) {
                shapeErased = true;
            }
            break;
        }
        case ShapeType::Triangle: {
            // 检查三角形是否与橡皮擦相交
            if (shape->trianglePoints.size() == 3) {
                // 检查每条边是否被擦除
                QList<bool> edgesErased(3, false);
                int erasedCount = 0;
                
                for (int i = 0; i < 3; ++i) {
                    QLineF edge(shape->trianglePoints[i], shape->trianglePoints[(i + 1) % 3]);
                    
                    // 创建边的路径
                    QPainterPath edgePath;
                    edgePath.moveTo(edge.p1());
                    edgePath.lineTo(edge.p2());
                    
                    QPainterPathStroker edgeStroker;
                    edgeStroker.setWidth(shape->pen().widthF());
                    edgeStroker.setCapStyle(Qt::RoundCap);
                    QPainterPath edgeStrokedPath = edgeStroker.createStroke(edgePath);
                    edgeStrokedPath = edgeStrokedPath.united(edgePath);
                    
                    if (edgeStrokedPath.intersects(eraserStrokedPath)) {
                        edgesErased[i] = true;
                        erasedCount++;
                    }
                }
                
                if (erasedCount == 0) {
                    // 没有边被擦除，保留三角形
                    remainingShapes.append(shape);
                } else if (erasedCount == 3) {
                    // 所有边都被擦除，删除三角形
                    shapeErased = true;
                } else {
                    // 部分边被擦除，将三角形转换为线段
                    for (int i = 0; i < 3; ++i) {
                        if (!edgesErased[i]) {
                            // 创建线段代替这条边
                            ShapePtr line = std::make_shared<Shape>(ShapeType::Line);
                            line->line = QLineF(shape->trianglePoints[i], shape->trianglePoints[(i + 1) % 3]);
                            line->setPen(shape->pen());
                            remainingShapes.append(line);
                        }
                    }
                    shapeErased = true; // 删除原三角形
                }
            }
            break;
        }
        }
        
        if (!shapeErased) {
            remainingShapes.append(shape);
        }
    }
    shapes = remainingShapes;
    
    // 检查并删除被擦除的矢量
    QList<VectorPtr> remainingVectors;
    for (const auto& vector : vectors) {
        // 检查矢量是否与橡皮擦相交
        QPainterPath vectorPath;
        vectorPath.moveTo(vector->startPoint);
        vectorPath.lineTo(vector->endPoint);
        
        // 箭头头部
        double angle = std::atan2(vector->endPoint.y() - vector->startPoint.y(),
                                  vector->endPoint.x() - vector->startPoint.x());
        double arrowSize = 15;
        QPointF arrowP1 = vector->endPoint - QPointF(std::cos(angle - M_PI / 6) * arrowSize,
                                                      std::sin(angle - M_PI / 6) * arrowSize);
        QPointF arrowP2 = vector->endPoint - QPointF(std::cos(angle + M_PI / 6) * arrowSize,
                                                      std::sin(angle + M_PI / 6) * arrowSize);
        QPolygonF arrowHead;
        arrowHead << vector->endPoint << arrowP1 << arrowP2;
        vectorPath.addPolygon(arrowHead);
        
        QPainterPathStroker vectorStroker;
        vectorStroker.setWidth(vector->pen().widthF());
        vectorStroker.setCapStyle(Qt::RoundCap);
        QPainterPath vectorStrokedPath = vectorStroker.createStroke(vectorPath);
        vectorStrokedPath = vectorStrokedPath.united(vectorPath);
        
        if (vectorStrokedPath.intersects(eraserStrokedPath)) {
            // 矢量被擦除，不添加到剩余列表
        } else {
            // 矢量未被擦除，保留
            remainingVectors.append(vector);
        }
    }
    vectors = remainingVectors;
}

void LayerManager::removeDrawable(DrawablePtr drawable)
{
    // 从笔画列表中删除
    auto strokeIt = std::find(strokes.begin(), strokes.end(), 
                              std::dynamic_pointer_cast<Stroke>(drawable));
    if (strokeIt != strokes.end()) {
        strokes.erase(strokeIt);
        return;
    }
    
    // 从图形列表中删除
    auto shapeIt = std::find(shapes.begin(), shapes.end(), 
                             std::dynamic_pointer_cast<Shape>(drawable));
    if (shapeIt != shapes.end()) {
        shapes.erase(shapeIt);
        return;
    }
    
    // 从矢量列表中删除
    auto vectorIt = std::find(vectors.begin(), vectors.end(), 
                              std::dynamic_pointer_cast<Vector>(drawable));
    if (vectorIt != vectors.end()) {
        vectors.erase(vectorIt);
        return;
    }
}

void LayerManager::addStrokeWithoutRecording(StrokePtr stroke)
{
    strokes.append(stroke);
}

void LayerManager::addShapeWithoutRecording(ShapePtr shape)
{
    shapes.append(shape);
}

void LayerManager::addVectorWithoutRecording(VectorPtr vector)
{
    vectors.append(vector);
}

void LayerManager::clearDrawingWithoutRecording()
{
    strokes.clear();
    shapes.clear();
    vectors.clear();
}