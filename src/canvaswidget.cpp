#include "canvaswidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QFileDialog>
#include <QDebug>
#include <QApplication>
#include <QClipboard>
#include <QInputDialog>

CanvasWidget::CanvasWidget(QWidget *parent)
    : QWidget(parent)
    , cacheValid(false)
{
    setMouseTracking(true);
    setAutoFillBackground(false);
    
    // 创建撤销管理器
    UndoManager* undoManager = new UndoManager();
    undoManager->setMaxSteps(10);
    layerManager.setUndoManager(undoManager);
    
    // 设置画布大小
    resize(1000, 700);
    
    // 初始化缓存
    canvasCache = QImage(size(), QImage::Format_ARGB32);
    canvasCache.fill(Qt::black);
}

CanvasWidget::~CanvasWidget()
{
}

void CanvasWidget::setTool(DrawingEngine::Tool tool)
{
    drawingEngine.setTool(tool);
    
    // 只在切换到非选择/旋转工具时才清除选中状态
    if (tool != DrawingEngine::Tool::Select && tool != DrawingEngine::Tool::Rotate) {
        transformSelectionManager.clearSelection();
    }
    
    update();
}

void CanvasWidget::setColor(const QColor& color)
{
    drawingEngine.setColor(color);
}

void CanvasWidget::setLineWidth(int width)
{
    drawingEngine.setLineWidth(width);
}

void CanvasWidget::setBackgroundColor(const QColor& color)
{
    layerManager.setBackgroundColor(color);
    cacheValid = false;
    update();
}

void CanvasWidget::setBackgroundImage(const QString& imagePath)
{
    QImage image(imagePath);
    if (!image.isNull()) {
        layerManager.setBackgroundImage(image);
        cacheValid = false;
        update();
    }
}

void CanvasWidget::clearCanvas()
{
    layerManager.clearDrawing();
    transformSelectionManager.clearSelection();
    cacheValid = false;
    update();
}

void CanvasWidget::copySelection()
{
    if (!transformSelectionManager.hasSelection()) {
        qDebug() << "No selection to copy";
        return;
    }
    
    QRectF selectionRect = transformSelectionManager.getCombinedBoundingRect();
    if (selectionRect.isEmpty()) {
        qDebug() << "Empty selection";
        return;
    }
    
    // 获取选择区域的图像
    QImage copiedImage = layerManager.getRegionImage(selectionRect.toRect(), size());
    
    // 复制到系统剪贴板
    QClipboard* clipboard = QApplication::clipboard();
    clipboard->setImage(copiedImage);
    
    qDebug() << "Copied selection:" << selectionRect;
    update();
}

void CanvasWidget::pasteSelection()

{

    QClipboard* clipboard = QApplication::clipboard();

    QImage image = clipboard->image();

    

    if (image.isNull()) {

        qDebug() << "No image in clipboard";

        return;

    }

    

    // 计算当前视图中心的画布坐标

    QPointF screenCenter = QPointF(width() / 2.0, height() / 2.0);

    QPointF canvasCenter = screenToCanvas(screenCenter.toPoint());

    

    // 在画布中心粘贴图片

    ShapePtr pastedImage = layerManager.pasteImage(image, canvasCenter.toPoint());

    

    // 自动选中粘贴的图像

    if (pastedImage) {

        transformSelectionManager.deselectAll();

        transformSelectionManager.selectObject(pastedImage);

        

        // 切换到选择工具，方便用户移动和缩放

        drawingEngine.setTool(DrawingEngine::Tool::Select);

    }

    

    qDebug() << "Pasted image at canvas center and selected it";

    update();

}

void CanvasWidget::undo()
{
    if (!layerManager.getUndoManager()) {
        qDebug() << "Undo manager not available";
        return;
    }
    
    if (!layerManager.getUndoManager()->canUndo()) {
        qDebug() << "Nothing to undo";
        return;
    }
    
    // 获取撤销栈顶部的操作
    const QStack<Operation>& undoStack = layerManager.getUndoManager()->getUndoStack();
    const Operation& operation = undoStack.top();
    
    switch (operation.type) {
    case OperationType::AddStroke:
    case OperationType::AddShape:
    case OperationType::AddVector: {
        // 撤销添加：删除对象
        for (const DrawablePtr& obj : operation.objects) {
            layerManager.removeDrawable(obj);
        }
        break;
    }
    case OperationType::DeleteObject: {
        // 撤销删除：重新添加对象
        for (const DrawablePtr& obj : operation.objects) {
            StrokePtr stroke = std::dynamic_pointer_cast<Stroke>(obj);
            ShapePtr shape = std::dynamic_pointer_cast<Shape>(obj);
            VectorPtr vector = std::dynamic_pointer_cast<Vector>(obj);
            
            if (stroke) {
                layerManager.addStrokeWithoutRecording(stroke);
            } else if (shape) {
                layerManager.addShapeWithoutRecording(shape);
            } else if (vector) {
                layerManager.addVectorWithoutRecording(vector);
            }
        }
        break;
    }
    case OperationType::ClearCanvas: {
        // 撤销清空：重新添加所有对象
        for (const DrawablePtr& obj : operation.objects) {
            StrokePtr stroke = std::dynamic_pointer_cast<Stroke>(obj);
            ShapePtr shape = std::dynamic_pointer_cast<Shape>(obj);
            VectorPtr vector = std::dynamic_pointer_cast<Vector>(obj);
            
            if (stroke) {
                layerManager.addStrokeWithoutRecording(stroke);
            } else if (shape) {
                layerManager.addShapeWithoutRecording(shape);
            } else if (vector) {
                layerManager.addVectorWithoutRecording(vector);
            }
        }
        break;
    }
    case OperationType::ModifyObject:
        // 撤销修改：恢复旧对象
        // TODO: 实现对象的修改和恢复
        break;
    }
    
    // 执行撤销
    layerManager.getUndoManager()->undo();
    update();
}

void CanvasWidget::redo()
{
    if (!layerManager.getUndoManager()) {
        qDebug() << "Undo manager not available";
        return;
    }
    
    if (!layerManager.getUndoManager()->canRedo()) {
        qDebug() << "Nothing to redo";
        return;
    }
    
    // 获取重做栈顶部的操作
    const QStack<Operation>& redoStack = layerManager.getUndoManager()->getRedoStack();
    const Operation& operation = redoStack.top();
    
    switch (operation.type) {
    case OperationType::AddStroke:
    case OperationType::AddShape:
    case OperationType::AddVector: {
        // 重做添加：重新添加对象
        for (const DrawablePtr& obj : operation.objects) {
            StrokePtr stroke = std::dynamic_pointer_cast<Stroke>(obj);
            ShapePtr shape = std::dynamic_pointer_cast<Shape>(obj);
            VectorPtr vector = std::dynamic_pointer_cast<Vector>(obj);
            
            if (stroke) {
                layerManager.addStrokeWithoutRecording(stroke);
            } else if (shape) {
                layerManager.addShapeWithoutRecording(shape);
            } else if (vector) {
                layerManager.addVectorWithoutRecording(vector);
            }
        }
        break;
    }
    case OperationType::DeleteObject: {
        // 重做删除：删除对象
        for (const DrawablePtr& obj : operation.objects) {
            layerManager.removeDrawable(obj);
        }
        break;
    }
    case OperationType::ClearCanvas: {
        // 重做清空：清空画布
        layerManager.clearDrawingWithoutRecording();
        break;
    }
    case OperationType::ModifyObject:
        // 重做修改：恢复新对象
        // TODO: 实现对象的修改和恢复
        break;
    }
    
    // 执行重做
    layerManager.getUndoManager()->redo();
    update();
}

void CanvasWidget::rotateSelection(qreal angle)
{
    if (!transformSelectionManager.hasSelection()) {
        return;
    }
    
    QPointF center = transformSelectionManager.getCombinedCenter();
    transformSelectionManager.rotateSelection(angle, center);
    update();
}

void CanvasWidget::setVectorLabel(const QString& label)
{
    drawingEngine.setVectorLabel(label);
}

void CanvasWidget::setShowVectorComponents(bool show)
{
    drawingEngine.setShowVectorComponents(show);
}

void CanvasWidget::setImageToPlace(const QImage& image)
{
    drawingEngine.setImageToPlace(image);
    drawingEngine.setTool(DrawingEngine::Tool::PlaceImage);
    isPlacingImage = true;
    update();
}

QImage CanvasWidget::cropArea(const QRectF& rect)
{
    // 创建一个足够大的图像来包含截取区域
    QSize imageSize = rect.size().toSize();
    QImage croppedImage(imageSize, QImage::Format_ARGB32);
    croppedImage.fill(Qt::transparent);
    
    // 创建画布变换来截取指定区域
    QTransform transform;
    transform.translate(-rect.left(), -rect.top());
    
    QPainter painter(&croppedImage);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setTransform(transform);
    
    // 渲染背景
    renderBackground(painter);
    
    // 渲染所有图层
    renderDrawing(painter);
    
    return croppedImage;
}

void CanvasWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 应用视图变换（缩放和平移）
    painter.translate(panOffset);
    painter.scale(zoomLevel, zoomLevel);
    
    // 渲染背景
    renderBackground(painter);
    
    // 渲染绘图层
    renderDrawing(painter);
    
    // 渲染当前绘制的内容
    renderCurrentDrawing(painter);
    
    // 渲染选择层
    renderSelection(painter);
}

void CanvasWidget::renderBackground(QPainter& painter)
{
    if (layerManager.hasBackgroundImage()) {
        QImage bgImage = layerManager.getBackgroundImage();
        
        // 计算画布的可见区域（在画布坐标系中）
        QRectF visibleRect = QRectF(screenToCanvas(QPoint(0, 0)), 
                                     screenToCanvas(QPoint(width(), height()))).normalized();
        
        // 绘制背景图，使其填充整个画布空间
        // 使用平铺模式，确保背景图在缩放和平移时正确显示
        painter.save();
        painter.setBrush(QBrush(bgImage));
        painter.setPen(Qt::NoPen);
        
        // 绘制一个足够大的矩形来覆盖整个可见区域
        // 使用背景图的原始大小作为平铺单元
        painter.drawRect(visibleRect);
        painter.restore();
    } else {
        // 纯色背景也需要覆盖整个画布区域
        // 计算画布的可见区域
        QRectF visibleRect = QRectF(screenToCanvas(QPoint(0, 0)), 
                                     screenToCanvas(QPoint(width(), height()))).normalized();
        
        painter.fillRect(visibleRect, layerManager.getBackgroundColor());
    }
}

void CanvasWidget::renderDrawing(QPainter& painter)
{
    // 绘制所有笔画
    for (const auto& stroke : layerManager.getStrokes()) {
        stroke->draw(painter);
    }
    
    // 绘制所有图形
    for (const auto& shape : layerManager.getShapes()) {
        shape->draw(painter);
    }
    
    // 绘制所有矢量
    for (const auto& vector : layerManager.getVectors()) {
        vector->draw(painter);
    }
}

void CanvasWidget::renderCurrentDrawing(QPainter& painter)
{
    DrawingEngine::Tool tool = drawingEngine.getTool();
    
    if (tool == DrawingEngine::Tool::Triangle) {
        // 显示正在绘制的三角形
        QList<QPointF> points = drawingEngine.getTrianglePoints();
        if (points.size() > 0) {
            painter.setPen(QPen(drawingEngine.getColor(), drawingEngine.getLineWidth()));
            painter.setBrush(Qt::NoBrush);
            
            // 绘制已有点
            for (const QPointF& point : points) {
                painter.drawEllipse(point, 3, 3);
            }
            
            // 绘制已连接的线段
            if (points.size() >= 2) {
                for (int i = 0; i < points.size() - 1; ++i) {
                    painter.drawLine(points[i], points[i + 1]);
                }
            }
            
            // 如果有两个点，显示提示
            if (points.size() == 2) {
                painter.setPen(QPen(Qt::gray, 1, Qt::DashLine));
                painter.drawLine(points[0], points[1]);
            }
            
            // 显示提示文本
            painter.setPen(Qt::black);
            painter.setFont(QFont("Arial", 10));
            QString hint = QString("已选择 %1/3 个点").arg(points.size());
            painter.drawText(10, 30, hint);
        }
    } else if (tool == DrawingEngine::Tool::Select) {
        // 显示选择工具提示
        if (transformSelectionManager.getSelectionMode() == TransformSelectionManager::SelectionMode::None ||
            transformSelectionManager.getSelectionMode() == TransformSelectionManager::SelectionMode::Selecting) {
            painter.setPen(Qt::black);
            painter.setFont(QFont("Arial", 10));
            painter.drawText(10, 30, "拖动鼠标选择区域，点击对象选择");
        }
    } else if (tool == DrawingEngine::Tool::Rotate) {
        // 显示旋转工具提示
        if (transformSelectionManager.hasSelection()) {
            painter.setPen(Qt::black);
            painter.setFont(QFont("Arial", 10));
            painter.drawText(10, 30, "拖动鼠标旋转选中的对象");
            
            // 高亮显示旋转中心
            QPointF rotationCenter = transformSelectionManager.getCombinedCenter();
            
            // 绘制旋转中心标记
            painter.setPen(QPen(Qt::red, 2, Qt::SolidLine));
            painter.setBrush(Qt::red);
            painter.drawEllipse(rotationCenter, 6, 6);
            
            // 绘制从旋转中心到鼠标的虚线
            if (transformSelectionManager.getSelectionMode() == TransformSelectionManager::SelectionMode::Transforming) {
                QPointF mousePos = mapFromGlobal(QCursor::pos());
                painter.setPen(QPen(Qt::red, 1, Qt::DashLine));
                painter.drawLine(rotationCenter, mousePos);
                
                // 显示角度信息
                QPointF center = rotationCenter;
                qreal startAngle = std::atan2(transformSelectionManager.getTransformStartPoint().y() - center.y(),
                                          transformSelectionManager.getTransformStartPoint().x() - center.x());
                qreal currentAngle = std::atan2(mousePos.y() - center.y(), mousePos.x() - center.x());
                qreal deltaAngle = currentAngle - startAngle;
                qreal degrees = qRadiansToDegrees(deltaAngle);
                
                painter.setPen(Qt::black);
                painter.setFont(QFont("Arial", 10));
                painter.drawText(rotationCenter + QPointF(15, -15), QString("%1°").arg(degrees, 0, 'f', 1));
            }
        } else {
            painter.setPen(Qt::black);
            painter.setFont(QFont("Arial", 10));
            painter.drawText(10, 30, "先使用选择工具选择对象");
        }
    } else if (tool == DrawingEngine::Tool::Vector) {
        // 显示矢量工具提示
        painter.setPen(Qt::black);
        painter.setFont(QFont("Arial", 10));
        painter.drawText(10, 30, "拖动鼠标绘制矢量（只能绘制在图形上）");
    } else if (tool == DrawingEngine::Tool::PlaceImage) {
        // 显示图片放置预览
        if (!drawingEngine.getImageToPlace().isNull()) {
            if (!isPlacingImage) {
                // 等待第一次点击确定左上角
                painter.setPen(Qt::black);
                painter.setFont(QFont("Arial", 10));
                painter.drawText(10, 30, "点击确定图片左上角位置");
            } else {
                // 显示预览
                QRectF rect = drawingEngine.getImagePlacementRect();
                if (!rect.isEmpty()) {
                    // 计算保持宽高比的最大尺寸
                    QImage img = drawingEngine.getImageToPlace();
                    QSizeF imgSize = img.size();
                    QSizeF rectSize = rect.size();
                    
                    qreal scaleX = rectSize.width() / imgSize.width();
                    qreal scaleY = rectSize.height() / imgSize.height();
                    qreal scale = qMin(scaleX, scaleY);
                    
                    QSizeF scaledSize = imgSize * scale;
                    QRectF finalRect = QRectF(imagePlacementStart, QSizeF(scaledSize));
                    
                    // 绘制半透明预览
                    QImage preview = img.scaled(scaledSize.toSize(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
                    painter.setOpacity(0.5);
                    painter.drawImage(finalRect.topLeft(), preview);
                    painter.setOpacity(1.0);
                    
                    // 绘制边框
                    painter.setPen(QPen(Qt::blue, 2, Qt::DashLine));
                    painter.setBrush(Qt::NoBrush);
                    painter.drawRect(finalRect);
                    
                    // 显示尺寸信息
                    painter.setPen(Qt::black);
                    painter.setFont(QFont("Arial", 10));
                    painter.drawText(10, 30, QString("图片放置: %1 x %2").arg(finalRect.width()).arg(finalRect.height()));
                }
            }
        }
    } else if (tool == DrawingEngine::Tool::CropArea) {
        // 显示截取区域
        auto mode = transformSelectionManager.getSelectionMode();
        if (mode == TransformSelectionManager::SelectionMode::Selecting) {
            QRectF selectionRect = transformSelectionManager.getSelectionRect();
            if (!selectionRect.isEmpty()) {
                painter.setPen(QPen(Qt::red, 2, Qt::DashLine));
                painter.setBrush(QColor(255, 0, 0, 30));
                painter.drawRect(selectionRect);
                
                // 显示尺寸信息
                painter.setPen(Qt::black);
                painter.setFont(QFont("Arial", 10));
                painter.drawText(10, 30, QString("截取区域: %1 x %2").arg(selectionRect.width()).arg(selectionRect.height()));
            } else {
                painter.setPen(Qt::black);
                painter.setFont(QFont("Arial", 10));
                painter.drawText(10, 30, "拖动鼠标选择截取区域");
            }
        }
    } else if (drawingEngine.isDrawing()) {
        if (tool == DrawingEngine::Tool::Pen || tool == DrawingEngine::Tool::Eraser) {
            drawingEngine.getCurrentStroke()->draw(painter);
        } else if (tool == DrawingEngine::Tool::Line || tool == DrawingEngine::Tool::Rect || 
                   tool == DrawingEngine::Tool::Circle || tool == DrawingEngine::Tool::Arrow) {
            drawingEngine.getCurrentShape()->draw(painter);
        } else if (tool == DrawingEngine::Tool::Vector) {
            drawingEngine.getCurrentVector()->draw(painter);
        }
    }
}

void CanvasWidget::renderSelection(QPainter& painter)
{
    auto mode = transformSelectionManager.getSelectionMode();
    
    if (mode == TransformSelectionManager::SelectionMode::Selecting) {
        // 绘制选择框
        QRectF selectionRect = transformSelectionManager.getSelectionRect();
        if (!selectionRect.isEmpty()) {
            // 半透明蓝色填充
            painter.setPen(QPen(Qt::blue, 2, Qt::DashLine));
            painter.setBrush(QColor(0, 0, 255, 50));
            painter.drawRect(selectionRect);
        }
    } else if (transformSelectionManager.hasSelection()) {
        // 绘制选中对象的边框
        QList<DrawablePtr> selectedObjects = transformSelectionManager.getSelectedObjects();
        
        if (!selectedObjects.isEmpty()) {
            // 统一的选中框样式
            painter.setPen(QPen(Qt::green, 2, Qt::DashLine));
            painter.setBrush(Qt::NoBrush);
            
            // 为每个选中的对象绘制选中框
            for (const DrawablePtr& obj : selectedObjects) {
                QRectF objBounds = obj->boundingRect();
                painter.drawRect(objBounds);
            }
            
            // 显示选中对象数量
            painter.setPen(Qt::black);
            painter.setFont(QFont("Arial", 10));
            QString info = QString("已选中 %1 个对象").arg(selectedObjects.size());
            painter.drawText(10, 30, info);
        }
    }
}

void CanvasWidget::mousePressEvent(QMouseEvent *event)
{
    // 右键拖拽移动画布
    if (event->button() == Qt::RightButton) {
        isPanning = true;
        lastPanPos = event->pos();
        return;
    }
    
    if (event->button() == Qt::LeftButton) {
        DrawingEngine::Tool tool = drawingEngine.getTool();
        // 将屏幕坐标转换为画布坐标
        QPointF pos = screenToCanvas(event->pos());
        
        if (tool == DrawingEngine::Tool::Select) {
            // 检查是否点击了某个对象
            DrawablePtr clickedObject = transformSelectionManager.findObjectAtPoint(pos, layerManager.getAllDrawables());
            
            if (clickedObject) {
                // 选择该对象
                if (!(event->modifiers() & Qt::ControlModifier)) {
                    // 如果没有按 Ctrl，先清除之前的选择
                    transformSelectionManager.deselectAll();
                }
                transformSelectionManager.selectObject(clickedObject);
                
                // 开始移动变换
                transformSelectionManager.startTransform(pos, TransformOperation::Move);
            } else {
                // 点击空白处，开始框选
                if (!(event->modifiers() & Qt::ControlModifier)) {
                    transformSelectionManager.deselectAll();
                }
                transformSelectionManager.setSelectionMode(TransformSelectionManager::SelectionMode::Selecting);
                transformSelectionManager.setSelectionRect(QRectF(pos, pos));
            }
        } else if (tool == DrawingEngine::Tool::Rotate) {
            if (transformSelectionManager.hasSelection()) {
                transformSelectionManager.startTransform(pos, TransformOperation::Rotate);
            }
        } else if (tool == DrawingEngine::Tool::Triangle) {
            // 三角形绘制：点击添加点
            drawingEngine.addTrianglePoint(pos);
            update();
            
            // 如果已经有三个点，完成绘制
            if (drawingEngine.getTrianglePointCount() == 3) {
                QPen pen;
                pen.setColor(drawingEngine.getColor());
                pen.setWidth(drawingEngine.getLineWidth());
                pen.setCapStyle(Qt::RoundCap);
                pen.setJoinStyle(Qt::RoundJoin);
                
                ShapePtr triangle = std::make_shared<Shape>(ShapeType::Triangle);
                triangle->setPen(pen);
                triangle->trianglePoints = drawingEngine.getTrianglePoints();
                
                layerManager.addShape(triangle);
                drawingEngine.endDrawing();
                drawingEngine.clearTrianglePoints(); // 清除三角形点，准备下一个三角形
                update();
            }
        } else if (tool == DrawingEngine::Tool::Vector) {
            // 矢量绘制：检查是否在图形上
            ShapePtr targetShape = transformSelectionManager.findShapeAtPoint(pos, layerManager.getAllShapes());
            if (targetShape) {
                transformSelectionManager.setVectorStartPoint(pos);
                transformSelectionManager.setVectorEndPoint(pos);
                transformSelectionManager.setCurrentTargetShape(targetShape);
                drawingEngine.startDrawing(pos);
            } else {
                qDebug() << "Vector must be drawn on a shape";
            }
        } else if (tool == DrawingEngine::Tool::PlaceImage) {
            // 图片放置：第一次点击确定左上角
            if (!drawingEngine.getImageToPlace().isNull()) {
                if (!isPlacingImage) {
                    // 第一次点击：确定左上角
                    imagePlacementStart = pos;
                    isPlacingImage = true;
                } else {
                    // 第二次点击：确定右下角并放置图片
                    QRectF rect = QRectF(imagePlacementStart, pos).normalized();
                    if (rect.width() > 5 && rect.height() > 5) {
                        // 计算保持宽高比的最大尺寸
                        QImage img = drawingEngine.getImageToPlace();
                        QSizeF imgSize = img.size();
                        QSizeF rectSize = rect.size();
                        
                        qreal scaleX = rectSize.width() / imgSize.width();
                        qreal scaleY = rectSize.height() / imgSize.height();
                        qreal scale = qMin(scaleX, scaleY);
                        
                        QSizeF scaledSize = imgSize * scale;
                        QRectF finalRect = QRectF(imagePlacementStart, QSizeF(scaledSize));
                        
                        // 创建图像形状
                        ShapePtr imageShape = std::make_shared<Shape>(ShapeType::Image);
                        imageShape->setImage(img.scaled(scaledSize.toSize(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                        imageShape->bounds = finalRect;
                        layerManager.addShape(imageShape);
                    }
                    isPlacingImage = false;
                    drawingEngine.setImageToPlace(QImage());
                    drawingEngine.setTool(DrawingEngine::Tool::Select);
                    update();
                }
            }
        } else if (tool == DrawingEngine::Tool::CropArea) {
            // 区域截取：开始选择截取区域
            transformSelectionManager.setSelectionMode(TransformSelectionManager::SelectionMode::Selecting);
            transformSelectionManager.setSelectionRect(QRectF(pos, pos));
        } else {
            // 开始绘制
            drawingEngine.startDrawing(pos);
        }
        
        update();
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    // 右键拖拽移动画布
    if (isPanning) {
        QPointF delta = event->pos() - lastPanPos;
        panOffset += delta;
        lastPanPos = event->pos();
        update();
        return;
    }
    
    DrawingEngine::Tool tool = drawingEngine.getTool();
    // 将屏幕坐标转换为画布坐标
    QPointF pos = screenToCanvas(event->pos());
    
    if (tool == DrawingEngine::Tool::Select) {
        auto mode = transformSelectionManager.getSelectionMode();
        
        if (mode == TransformSelectionManager::SelectionMode::Selecting) {
            // 更新选择框
            QRectF selectionRect = QRectF(transformSelectionManager.getSelectionRect().topLeft(), pos).normalized();
            transformSelectionManager.setSelectionRect(selectionRect);
        } else if (mode == TransformSelectionManager::SelectionMode::Transforming) {
            // 更新变换
            transformSelectionManager.updateTransform(pos);
        }
    } else if (tool == DrawingEngine::Tool::Rotate) {
        if (transformSelectionManager.getSelectionMode() == TransformSelectionManager::SelectionMode::Transforming) {
            transformSelectionManager.updateTransform(pos);
        }
    } else if (tool == DrawingEngine::Tool::PlaceImage) {
        // 更新图片放置区域
        if (isPlacingImage) {
            QRectF rect = QRectF(imagePlacementStart, pos).normalized();
            drawingEngine.setImagePlacementRect(rect);
        }
    } else if (tool == DrawingEngine::Tool::CropArea) {
        // 更新截取区域
        auto mode = transformSelectionManager.getSelectionMode();
        if (mode == TransformSelectionManager::SelectionMode::Selecting) {
            QRectF selectionRect = QRectF(transformSelectionManager.getSelectionRect().topLeft(), pos).normalized();
            transformSelectionManager.setSelectionRect(selectionRect);
        }
    } else {
        // 继续绘制
        if (drawingEngine.isDrawing()) {
            drawingEngine.continueDrawing(pos);
            if (tool == DrawingEngine::Tool::Vector) {
                transformSelectionManager.setVectorEndPoint(pos);
            }
        }
    }
    
    update();
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event)
{
    // 右键拖拽结束
    if (event->button() == Qt::RightButton) {
        isPanning = false;
        return;
    }
    
    if (event->button() == Qt::LeftButton) {
        DrawingEngine::Tool tool = drawingEngine.getTool();
        // 将屏幕坐标转换为画布坐标
        QPointF pos = screenToCanvas(event->pos());
        
        if (tool == DrawingEngine::Tool::Select) {
            auto mode = transformSelectionManager.getSelectionMode();
            
            if (mode == TransformSelectionManager::SelectionMode::Selecting) {
                // 完成框选
                QRectF selectionRect = QRectF(transformSelectionManager.getSelectionRect().topLeft(), pos).normalized();
                transformSelectionManager.setSelectionRect(selectionRect);
                
                if (selectionRect.width() > 5 && selectionRect.height() > 5) {
                    transformSelectionManager.selectObjectsInRect(selectionRect, layerManager.getAllDrawables());
                }
                transformSelectionManager.setSelectionMode(TransformSelectionManager::SelectionMode::None);
            } else if (mode == TransformSelectionManager::SelectionMode::Transforming) {
                // 完成变换
                transformSelectionManager.endTransform();
            }
        } else if (tool == DrawingEngine::Tool::Rotate) {
            if (transformSelectionManager.getSelectionMode() == TransformSelectionManager::SelectionMode::Transforming) {
                transformSelectionManager.endTransform();
            }
        } else if (tool == DrawingEngine::Tool::CropArea) {
            // 完成区域截取
            auto mode = transformSelectionManager.getSelectionMode();
            if (mode == TransformSelectionManager::SelectionMode::Selecting) {
                QRectF selectionRect = QRectF(transformSelectionManager.getSelectionRect().topLeft(), pos).normalized();
                if (selectionRect.width() > 5 && selectionRect.height() > 5) {
                    // 截取区域
                    QImage croppedImage = cropArea(selectionRect);
                    
                    // 复制到剪贴板
                    QClipboard* clipboard = QApplication::clipboard();
                    clipboard->setImage(croppedImage);
                    
                    qDebug() << "Area cropped and copied to clipboard, image size:" << croppedImage.size();
                    
                    // 保持选择框显示，不立即清除
                    // transformSelectionManager.setSelectionMode(TransformSelectionManager::SelectionMode::None);
                    // transformSelectionManager.setSelectionRect(QRectF());
                } else {
                    // 区域太小，清除选择
                    transformSelectionManager.setSelectionMode(TransformSelectionManager::SelectionMode::None);
                    transformSelectionManager.setSelectionRect(QRectF());
                }
                update();
            }
        } else {
            // 完成绘制
            if (drawingEngine.isDrawing()) {
                drawingEngine.endDrawing();
                
                // 将绘制的内容添加到图层
                if (tool == DrawingEngine::Tool::Pen) {
                    layerManager.addStroke(drawingEngine.getCurrentStroke());
                } else if (tool == DrawingEngine::Tool::Eraser) {
                    layerManager.eraseWithStroke(drawingEngine.getCurrentStroke());
                } else if (tool == DrawingEngine::Tool::Line || tool == DrawingEngine::Tool::Rect || 
                           tool == DrawingEngine::Tool::Circle || tool == DrawingEngine::Tool::Arrow) {
                    layerManager.addShape(drawingEngine.getCurrentShape());
                } else if (tool == DrawingEngine::Tool::Vector) {
                    VectorPtr vector = drawingEngine.getCurrentVector();
                    if (vector && transformSelectionManager.getCurrentTargetShape()) {
                        vector->attachToShape(transformSelectionManager.getCurrentTargetShape(), 
                                              transformSelectionManager.getVectorStartPoint());
                        layerManager.addVector(vector);
                        transformSelectionManager.setCurrentTargetShape(nullptr);
                    }
                }
                
                update();
            }
        }
    }
}

void CanvasWidget::wheelEvent(QWheelEvent *event)
{
    // 滚轮缩放
    qreal delta = event->angleDelta().y();
    qreal scaleFactor = 1.1;
    
    if (delta > 0) {
        zoomLevel *= scaleFactor;
    } else {
        zoomLevel /= scaleFactor;
    }
    
    // 限制缩放范围
    zoomLevel = qBound(0.1, zoomLevel, 10.0);
    
    // 以鼠标位置为中心缩放
    QPointF mousePos = event->position();
    QPointF canvasMousePos = screenToCanvas(mousePos.toPoint());
    
    // 调整平移偏移，使鼠标位置下的画布点保持不变
    QPointF newCanvasMousePos = screenToCanvas(mousePos.toPoint());
    panOffset += (newCanvasMousePos - canvasMousePos) * zoomLevel;
    
    update();
}

QPointF CanvasWidget::screenToCanvas(const QPoint& screenPos) const
{
    return (QPointF(screenPos) - panOffset) / zoomLevel;
}

QPoint CanvasWidget::canvasToScreen(const QPointF& canvasPos) const
{
    return (canvasPos * zoomLevel + panOffset).toPoint();
}

void CanvasWidget::updateCanvasCache()
{
    // 简化实现，暂不使用缓存
    cacheValid = false;
}