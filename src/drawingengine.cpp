#include "drawingengine.h"

DrawingEngine::DrawingEngine()
    : currentTool(Tool::Pen)
    , currentColor(Qt::white)
    , lineWidth(3)
    , drawing(false)
    , vectorLabel("F")
    , showVectorComponents(false)
{
}

DrawingEngine::~DrawingEngine()
{
}

void DrawingEngine::setTool(Tool tool)
{
    currentTool = tool;
}

DrawingEngine::Tool DrawingEngine::getTool() const
{
    return currentTool;
}

void DrawingEngine::setColor(const QColor& color)
{
    currentColor = color;
}

QColor DrawingEngine::getColor() const
{
    return currentColor;
}

void DrawingEngine::setLineWidth(int width)
{
    lineWidth = width;
}

int DrawingEngine::getLineWidth() const
{
    return lineWidth;
}

void DrawingEngine::startDrawing(const QPointF& point)
{
    drawing = true;
    startPoint = point;
    
    QPen pen;
    pen.setColor(currentColor);
    pen.setWidth(lineWidth);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    
    switch (currentTool) {
    case Tool::Pen:
        currentStroke = std::make_shared<Stroke>();
        currentStroke->path = QPainterPath(point);
        currentStroke->setPen(pen);
        currentStroke->isEraser = false;
        break;
    case Tool::Eraser:
        currentStroke = std::make_shared<Stroke>();
        currentStroke->path = QPainterPath(point);
        currentStroke->setPen(pen);
        currentStroke->isEraser = true;
        break;
    case Tool::Line:
        currentShape = std::make_shared<Shape>(ShapeType::Line);
        currentShape->setPen(pen);
        currentShape->line = QLineF(point, point);
        break;
    case Tool::Rect:
        currentShape = std::make_shared<Shape>(ShapeType::Rect);
        currentShape->setPen(pen);
        currentShape->bounds = QRectF(point, point);
        break;
    case Tool::Circle:
        currentShape = std::make_shared<Shape>(ShapeType::Circle);
        currentShape->setPen(pen);
        currentShape->center = point;
        currentShape->radius = 0;
        break;
    case Tool::Arrow:
        currentShape = std::make_shared<Shape>(ShapeType::Arrow);
        currentShape->setPen(pen);
        currentShape->line = QLineF(point, point);
        break;
    case Tool::Triangle:
        trianglePoints.clear();
        trianglePoints.append(point);
        break;
    case Tool::Vector:
        currentVector = std::make_shared<Vector>();
        currentVector->startPoint = point;
        currentVector->endPoint = point;
        currentVector->setPen(pen);
        currentVector->color = currentColor;
        currentVector->label = vectorLabel;
        currentVector->showComponents = showVectorComponents;
        currentVector->showLabel = true;
        currentVector->calculateVector();
        break;
    case Tool::Select:
    case Tool::Rotate:
        // 选择和旋转工具不产生绘制内容
        break;
    }
}

void DrawingEngine::continueDrawing(const QPointF& point)
{
    if (!drawing) return;
    
    switch (currentTool) {
    case Tool::Pen:
    case Tool::Eraser:
        currentStroke->path.lineTo(point);
        break;
    case Tool::Line:
        currentShape->line = QLineF(startPoint, point);
        break;
    case Tool::Rect:
        currentShape->bounds = QRectF(startPoint, point).normalized();
        break;
    case Tool::Circle:
        currentShape->radius = QLineF(startPoint, point).length();
        break;
    case Tool::Arrow:
        currentShape->line = QLineF(startPoint, point);
        break;
    case Tool::Triangle:
        // 三角形通过点击添加点，不需要拖动
        break;
    case Tool::Vector:
        currentVector->endPoint = point;
        currentVector->calculateVector();
        break;
    case Tool::Select:
    case Tool::Rotate:
        // 选择和旋转工具不产生绘制内容
        break;
    }
}

void DrawingEngine::endDrawing()
{
    drawing = false;
}

StrokePtr DrawingEngine::getCurrentStroke() const
{
    return currentStroke;
}

ShapePtr DrawingEngine::getCurrentShape() const
{
    return currentShape;
}

VectorPtr DrawingEngine::getCurrentVector() const
{
    return currentVector;
}

bool DrawingEngine::isDrawing() const
{
    return drawing;
}

int DrawingEngine::getTrianglePointCount() const
{
    return trianglePoints.size();
}

void DrawingEngine::addTrianglePoint(const QPointF& point)
{
    trianglePoints.append(point);
}

QList<QPointF> DrawingEngine::getTrianglePoints() const
{
    return trianglePoints;
}

void DrawingEngine::clearTrianglePoints()
{
    trianglePoints.clear();
}

void DrawingEngine::setVectorLabel(const QString& label)
{
    vectorLabel = label;
}

QString DrawingEngine::getVectorLabel() const
{
    return vectorLabel;
}

void DrawingEngine::setShowVectorComponents(bool show)
{
    showVectorComponents = show;
}

bool DrawingEngine::getShowVectorComponents() const
{
    return showVectorComponents;
}

// 图片放置
void DrawingEngine::setImageToPlace(const QImage& image)
{
    imageToPlace = image;
    imagePlacementRect = QRectF();
}

QImage DrawingEngine::getImageToPlace() const
{
    return imageToPlace;
}

void DrawingEngine::setImagePlacementRect(const QRectF& rect)
{
    imagePlacementRect = rect;
}

QRectF DrawingEngine::getImagePlacementRect() const
{
    return imagePlacementRect;
}

// 区域截取
void DrawingEngine::setCropRect(const QRectF& rect)
{
    cropRect = rect;
}

QRectF DrawingEngine::getCropRect() const
{
    return cropRect;
}