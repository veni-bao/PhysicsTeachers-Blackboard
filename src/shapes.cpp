#include "shapes.h"
#include <QPainter>
#include <QDebug>

// ========== Drawable 类实现 ==========

Drawable::Drawable()
    : m_pen(Qt::white)
    , m_rotationAngle(0)
    , m_isSelected(false)
    , m_id(0)
{
    static int nextId = 1;
    m_id = nextId++;
}

Drawable::~Drawable() = default;

void Drawable::rotate(qreal angle, const QPointF& centerPoint) {
    m_rotationAngle += angle;
}

QTransform Drawable::transform() const {
    QTransform t;
    t.rotate(qRadiansToDegrees(m_rotationAngle));
    return t;
}

void Drawable::applyTransform(const QTransform& transform) {
    // 由子类实现具体变换
    Q_UNUSED(transform);
}

void Drawable::scale(qreal factor, const QPointF& center) {
    // 由子类实现具体缩放
    Q_UNUSED(factor);
    Q_UNUSED(center);
}

// ========== Shape 类实现 ==========

Shape::Shape()
    : Drawable()
    , type(ShapeType::Line)
    , radius(0)
{
}

Shape::Shape(ShapeType shapeType)
    : Drawable()
    , type(shapeType)
    , radius(0)
{
}

void Shape::draw(QPainter& painter) const {
    painter.save();
    
    // 应用旋转变换（只应用一次）
    if (std::abs(m_rotationAngle) > 0.0001) {
        QPointF center = position();
        painter.translate(center);
        painter.rotate(qRadiansToDegrees(m_rotationAngle));
        painter.translate(-center);
    }
    
    painter.setPen(m_pen);
    
    switch (type) {
    case ShapeType::Line:
        painter.drawLine(line);
        break;
    case ShapeType::Rect:
        // 直接绘制矩形，旋转变换已经在上面应用
        painter.drawRect(bounds);
        break;
    case ShapeType::Circle:
        painter.drawEllipse(center, radius, radius);
        break;
    case ShapeType::Arrow: {
        // 绘制直线
        painter.drawLine(line);
        
        // 绘制箭头头部
        double angle = std::atan2(line.dy(), line.dx());
        double arrowSize = 15;
        
        QPointF arrowP1 = line.p2() - QPointF(std::cos(angle - M_PI / 6) * arrowSize,
                                              std::sin(angle - M_PI / 6) * arrowSize);
        QPointF arrowP2 = line.p2() - QPointF(std::cos(angle + M_PI / 6) * arrowSize,
                                              std::sin(angle + M_PI / 6) * arrowSize);
        
        QPolygonF arrowHead;
        arrowHead << line.p2() << arrowP1 << arrowP2;
        painter.setBrush(m_pen.color());
        painter.drawPolygon(arrowHead);
        break;
    }
    case ShapeType::Triangle:
        if (trianglePoints.size() == 3) {
            QPolygonF triangle(trianglePoints);
            painter.drawPolygon(triangle);
        }
        break;
    case ShapeType::Image:
        if (!image.isNull()) {
            painter.drawImage(bounds.topLeft(), image);
        }
        break;
    case ShapeType::Vector:
        // Vector 类有自己的绘制方法
        break;
    }
    
    painter.restore();
}

QRectF Shape::boundingRect() const {
    switch (type) {
    case ShapeType::Line:
    case ShapeType::Arrow:
        return QRectF(line.p1(), line.p2()).normalized();
    case ShapeType::Rect:
    case ShapeType::Image:
        return bounds;
    case ShapeType::Circle:
        return QRectF(center.x() - radius, center.y() - radius, radius * 2, radius * 2);
    case ShapeType::Triangle:
        if (trianglePoints.size() == 3) {
            QPolygonF triangle(trianglePoints);
            return triangle.boundingRect();
        }
        return QRectF();
    case ShapeType::Vector:
        // Vector 类有自己的 boundingRect 实现
        return QRectF();
    }
    return QRectF();
}

QList<QPointF> Shape::getControlPoints() const {
    QList<QPointF> points;
    
    switch (type) {
    case ShapeType::Line:
        points << line.p1() << line.p2();
        break;
    case ShapeType::Rect:
        points << bounds.topLeft() << bounds.topRight()
               << bounds.bottomRight() << bounds.bottomLeft();
        break;
    case ShapeType::Circle:
        points << QPointF(center.x() + radius, center.y())
               << QPointF(center.x() - radius, center.y())
               << QPointF(center.x(), center.y() + radius)
               << QPointF(center.x(), center.y() - radius);
        break;
    case ShapeType::Arrow:
        points << line.p1() << line.p2();
        break;
    case ShapeType::Triangle:
        points = trianglePoints;
        break;
    case ShapeType::Image:
        points << bounds.topLeft() << bounds.topRight()
               << bounds.bottomRight() << bounds.bottomLeft();
        break;
    }
    
    return points;
}

void Shape::move(const QPointF& delta) {
    switch (type) {
    case ShapeType::Line:
        line.translate(delta);
        break;
    case ShapeType::Rect:
        bounds.translate(delta);
        break;
    case ShapeType::Circle:
        center += delta;
        break;
    case ShapeType::Arrow:
        line.translate(delta);
        break;
    case ShapeType::Triangle:
        for (int i = 0; i < trianglePoints.size(); ++i) {
            trianglePoints[i] += delta;
        }
        break;
    case ShapeType::Image:
        bounds.translate(delta);
        break;
    }
}

void Shape::rotate(qreal angle, const QPointF& centerPoint)

{

    // 更新旋转角度

    Drawable::rotate(angle, centerPoint);

    

    // 对于矩形和图像，旋转时需要更新 bounds

    // 因为矩形/图像的旋转是通过 bounds + rotationAngle 实现的

    // 自转时，bounds 保持不变，只改变 rotationAngle

    // 这样在绘制时会应用旋转变换

    

    // 注意：这里不需要修改 bounds，因为绘制时会应用旋转变换

    // bounds 始终表示未旋转时的边界矩形

}



void Shape::rotateAroundPoint(qreal angle, const QPointF& rotationCenter, const QPointF& objectCenter)

{

    // 围绕指定点旋转图形（公转），不改变图形自身的旋转角度

    

    // 计算对象中心相对于旋转中心的偏移

    QPointF offset = objectCenter - rotationCenter;

    

    // 应用旋转变换

    QTransform t;

    t.translate(rotationCenter.x(), rotationCenter.y());

    t.rotate(qRadiansToDegrees(angle));

    t.translate(-rotationCenter.x(), -rotationCenter.y());

    

    // 根据图形类型应用变换

    switch (type) {

    case ShapeType::Line:

    case ShapeType::Arrow: {

        // 围绕旋转中心旋转线段

        line = QLineF(t.map(line.p1()), t.map(line.p2()));

        break;

    }

    case ShapeType::Rect:

        case ShapeType::Image: {

            // 围绕旋转中心旋转矩形：只移动位置，不改变尺寸

            QPointF rectCenter = bounds.center();

            QPointF newCenter = t.map(rectCenter);

            QPointF offset = newCenter - rectCenter;

            bounds.translate(offset);

            break;

        }

    case ShapeType::Circle: {

        // 围绕旋转中心旋转圆形

        center = t.map(center);

        break;

    }

    case ShapeType::Triangle: {

        // 围绕旋转中心旋转三角形

        for (int i = 0; i < trianglePoints.size(); ++i) {

            trianglePoints[i] = t.map(trianglePoints[i]);

        }

        break;

    }

    case ShapeType::Vector: {

            // 围绕旋转中心旋转矢量

            Vector* vec = dynamic_cast<Vector*>(this);

            if (vec) {

                vec->startPoint = t.map(vec->startPoint);

                vec->endPoint = t.map(vec->endPoint);

            }

            break;

        }

    }

}

void Shape::scale(qreal factor, const QPointF& center) {
    // 根据图形类型进行缩放
    switch (type) {
    case ShapeType::Rect:
    case ShapeType::Image: {
        // 矩形缩放：围绕中心缩放
        QPointF rectCenter = bounds.center();
        qreal newWidth = bounds.width() * factor;
        qreal newHeight = bounds.height() * factor;
        qreal newX = rectCenter.x() - newWidth / 2;
        qreal newY = rectCenter.y() - newHeight / 2;
        bounds = QRectF(newX, newY, newWidth, newHeight);
        break;
    }
    case ShapeType::Circle: {
        // 圆形缩放：缩放半径
        radius *= factor;
        break;
    }
    case ShapeType::Line:
    case ShapeType::Arrow: {
        // 直线/箭头缩放：围绕中心缩放
        QPointF lineCenter = (line.p1() + line.p2()) / 2;
        QPointF p1 = line.p1() - lineCenter;
        QPointF p2 = line.p2() - lineCenter;
        line = QLineF(lineCenter + p1 * factor, lineCenter + p2 * factor);
        break;
    }
    case ShapeType::Triangle: {
        // 三角形缩放：围绕中心缩放
        QPointF triCenter = position();
        for (int i = 0; i < trianglePoints.size(); ++i) {
            QPointF delta = trianglePoints[i] - triCenter;
            trianglePoints[i] = triCenter + delta * factor;
        }
        break;
    }
    }
}

void Shape::setImage(const QImage& img)
{
    image = img;
}

QImage Shape::getImage() const
{
    return image;
}

QPointF Shape::position() const {
    switch (type) {
    case ShapeType::Line:
    case ShapeType::Arrow:
        return (line.p1() + line.p2()) / 2;
    case ShapeType::Rect:
    case ShapeType::Image:
        return bounds.center();
    case ShapeType::Circle:
        return center;
    case ShapeType::Triangle:
        if (!trianglePoints.isEmpty()) {
            QPointF sum;
            for (const QPointF& pt : trianglePoints) {
                sum += pt;
            }
            return sum / trianglePoints.size();
        }
        break;
    }
    return QPointF();
}

void Shape::setPosition(const QPointF& pos) {
    QPointF delta = pos - position();
    move(delta);
}

bool Shape::contains(const QPointF& point) const {
    const qreal tolerance = 10.0; // 点击容差
    
    switch (type) {
    case ShapeType::Rect:
    case ShapeType::Image:
        // 矩形和图像：检查点是否在边界矩形内（带容差）
        return bounds.adjusted(-tolerance, -tolerance, tolerance, tolerance).contains(point);
    case ShapeType::Circle: {
        // 圆形：检查点是否在圆内
        qreal dx = point.x() - center.x();
        qreal dy = point.y() - center.y();
        qreal distance = std::sqrt(dx * dx + dy * dy);
        return distance <= radius + tolerance;
    }
    case ShapeType::Line:
    case ShapeType::Arrow: {
        // 直线和箭头：检查点是否在线段附近
        QLineF lineSegment(line);
        
        // 计算点到线段的垂直距离
        qreal dx = line.p2().x() - line.p1().x();
        qreal dy = line.p2().y() - line.p1().y();
        qreal len = std::sqrt(dx * dx + dy * dy);
        
        if (len < 0.001) {
            // 线段长度为0，检查点到端点的距离
            return QLineF(point, line.p1()).length() <= tolerance;
        }
        
        // 计算点到直线的距离
        qreal t = ((point.x() - line.p1().x()) * dx + (point.y() - line.p1().y()) * dy) / (len * len);
        
        // 限制 t 在 [0, 1] 范围内
        t = qMax(0.0, qMin(1.0, t));
        
        // 计算投影点
        QPointF projection = line.p1() + QPointF(dx * t, dy * t);
        
        // 计算距离
        qreal distance = QLineF(point, projection).length();
        
        return distance <= tolerance;
    }
    case ShapeType::Triangle: {
        // 三角形：检查点是否在三角形内或附近
        if (trianglePoints.size() != 3) return false;
        QPolygonF triangle(trianglePoints);
        if (triangle.containsPoint(point, Qt::OddEvenFill)) {
            return true;
        }
        // 检查点是否在三角形边附近
        for (int i = 0; i < 3; ++i) {
            QLineF edge(trianglePoints[i], trianglePoints[(i + 1) % 3]);
            qreal dx = edge.p2().x() - edge.p1().x();
            qreal dy = edge.p2().y() - edge.p1().y();
            qreal len = std::sqrt(dx * dx + dy * dy);
            
            if (len < 0.001) continue;
            
            qreal t = ((point.x() - edge.p1().x()) * dx + (point.y() - edge.p1().y()) * dy) / (len * len);
            t = qMax(0.0, qMin(1.0, t));
            QPointF projection = edge.p1() + QPointF(dx * t, dy * t);
            qreal distance = QLineF(point, projection).length();
            
            if (distance <= tolerance) {
                return true;
            }
        }
        return false;
    }
    }
    return false;
}

QString Shape::typeString() const {
    switch (type) {
    case ShapeType::Line: return "Line";
    case ShapeType::Rect: return "Rect";
    case ShapeType::Circle: return "Circle";
    case ShapeType::Arrow: return "Arrow";
    case ShapeType::Triangle: return "Triangle";
    case ShapeType::Image: return "Image";
    case ShapeType::Vector: return "Vector";
    }
    return "Unknown";
}

void Shape::resize(int controlPointIndex, const QPointF& newPos) {
    Q_UNUSED(controlPointIndex);
    Q_UNUSED(newPos);
    // 简化实现，暂不支持调整大小
}

// ========== Stroke 类实现 ==========

Stroke::Stroke()
    : Drawable()
    , isEraser(false)
{
}

void Stroke::draw(QPainter& painter) const {
    painter.save();
    
    // 应用旋转变换
    if (std::abs(m_rotationAngle) > 0.0001) {
        QPointF center = position();
        painter.translate(center);
        painter.rotate(qRadiansToDegrees(m_rotationAngle));
        painter.translate(-center);
    }
    
    painter.setPen(m_pen);
    painter.drawPath(path);
    
    // 绘制选中状态
    if (m_isSelected) {
        painter.setPen(QPen(Qt::blue, 2, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(path.boundingRect());
    }
    
    painter.restore();
}

QRectF Stroke::boundingRect() const {
    return path.boundingRect();
}

QList<QPointF> Stroke::getControlPoints() const {
    QList<QPointF> points;
    QRectF bounds = path.boundingRect();
    points << bounds.topLeft() << bounds.topRight()
           << bounds.bottomRight() << bounds.bottomLeft();
    return points;
}

void Stroke::move(const QPointF& delta) {
    path.translate(delta);
}

QPointF Stroke::position() const {
    QRectF bounds = path.boundingRect();
    return bounds.center();
}

void Stroke::setPosition(const QPointF& pos) {
    QPointF delta = pos - position();
    path.translate(delta);
}

bool Stroke::contains(const QPointF& point) const {
    return path.contains(point);
}

QString Stroke::typeString() const {
    return isEraser ? "Eraser" : "Stroke";
}

void Stroke::rotate(qreal angle, const QPointF& centerPoint)

{

    // 只更新旋转角度，不修改路径数据

    Drawable::rotate(angle, centerPoint);

}



void Stroke::rotateAroundPoint(qreal angle, const QPointF& rotationCenter, const QPointF& objectCenter)

{

    // 围绕指定点旋转路径（公转），不改变路径自身的旋转角度

    QTransform t;

    t.translate(rotationCenter.x(), rotationCenter.y());

    t.rotate(qRadiansToDegrees(angle));

    t.translate(-rotationCenter.x(), -rotationCenter.y());

    path = t.map(path);

}

// ========== Vector 类实现 ==========

Vector::Vector()
    : Shape(ShapeType::Vector)
    , isAttachedToShape(false)
    , showComponents(false)
    , showLabel(true)
{
}

void Vector::draw(QPainter& painter) const {
    painter.save();
    
    // 应用旋转变换
    if (std::abs(m_rotationAngle) > 0.0001) {
        QPointF center = position();
        painter.translate(center);
        painter.rotate(qRadiansToDegrees(m_rotationAngle));
        painter.translate(-center);
    }
    
    // 绘制主线
    QPen vectorPen(color, 3);
    vectorPen.setCapStyle(Qt::RoundCap);
    painter.setPen(vectorPen);
    painter.drawLine(startPoint, endPoint);
    
    // 绘制箭头
    double angle = std::atan2(endPoint.y() - startPoint.y(), 
                              endPoint.x() - startPoint.x());
    double arrowSize = 15;
    
    QPointF arrowP1 = endPoint - QPointF(std::cos(angle - M_PI / 6) * arrowSize,
                                         std::sin(angle - M_PI / 6) * arrowSize);
    QPointF arrowP2 = endPoint - QPointF(std::cos(angle + M_PI / 6) * arrowSize,
                                         std::sin(angle + M_PI / 6) * arrowSize);
    
    QPolygonF arrowHead;
    arrowHead << endPoint << arrowP1 << arrowP2;
    painter.setBrush(color);
    painter.drawPolygon(arrowHead);
    
    // 绘制标签
    if (showLabel && !label.isEmpty()) {
        QFont font = painter.font();
        font.setPointSize(12);
        font.setBold(true);
        painter.setFont(font);
        painter.setPen(color);
        painter.drawText(startPoint + QPointF(10, -10), label);
    }
    
    // 绘制正交分解
    if (showComponents) {
        Components comps = getOrthogonalComponents();
        
        // X分量（红色）
        painter.setPen(QPen(Qt::red, 2));
        painter.drawLine(comps.xStart.toPointF(), (comps.xStart + comps.xComponent).toPointF());
        
        // Y分量（蓝色）
        painter.setPen(QPen(Qt::blue, 2));
        painter.drawLine(comps.yStart.toPointF(), (comps.yStart + comps.yComponent).toPointF());
        
        // 分量标签
        QFont font = painter.font();
        font.setPointSize(10);
        painter.setFont(font);
        
        painter.setPen(Qt::red);
        painter.drawText(comps.xStart.toPointF() + QPointF(comps.xComponent.x() / 2, -5), 
                         QString("Fx = %1").arg(comps.xComponent.x(), 0, 'f', 2));
        
        painter.setPen(Qt::blue);
        painter.drawText(comps.yStart.toPointF() + QPointF(5, comps.yComponent.y() / 2), 
                         QString("Fy = %1").arg(comps.yComponent.y(), 0, 'f', 2));
    }
    
    // 绘制选中状态
    if (m_isSelected) {
        painter.setPen(QPen(Qt::blue, 2, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(boundingRect());
    }
    
    painter.restore();
}

QRectF Vector::boundingRect() const {
    QRectF bounds = QRectF(startPoint, endPoint).normalized();
    bounds.adjust(-10, -10, 10, 10); // 添加箭头和标签的空间
    
    // 包含分量
    if (showComponents) {
        Components comps = getOrthogonalComponents();
        bounds = bounds.united(QRectF(comps.xStart.toPointF(), (comps.xStart + comps.xComponent).toPointF()));
        bounds = bounds.united(QRectF(comps.yStart.toPointF(), (comps.yStart + comps.yComponent).toPointF()));
    }
    
    return bounds;
}

QList<QPointF> Vector::getControlPoints() const {
    QList<QPointF> points;
    points << startPoint << endPoint;
    return points;
}

void Vector::move(const QPointF& delta) {
    startPoint += delta;
    endPoint += delta;
}

QPointF Vector::position() const {
    return (startPoint + endPoint) / 2;
}

void Vector::setPosition(const QPointF& pos) {
    QPointF delta = pos - position();
    startPoint += delta;
    endPoint += delta;
}

bool Vector::contains(const QPointF& point) const {
    // 检查点是否在主线段附近
    QLineF vectorLine(startPoint, endPoint);
    
    // 计算点到线段的垂直距离
    qreal dx = endPoint.x() - startPoint.x();
    qreal dy = endPoint.y() - startPoint.y();
    qreal len = std::sqrt(dx * dx + dy * dy);
    
    if (len < 0.001) {
        // 线段长度为0，检查点到端点的距离
        return QLineF(point, startPoint).length() <= 10.0;
    }
    
    // 计算点到直线的距离
    qreal t = ((point.x() - startPoint.x()) * dx + (point.y() - startPoint.y()) * dy) / (len * len);
    
    // 限制 t 在 [0, 1] 范围内
    t = qMax(0.0, qMin(1.0, t));
    
    // 计算投影点
    QPointF projection = startPoint + QPointF(dx * t, dy * t);
    
    // 计算距离
    qreal distance = QLineF(point, projection).length();
    
    if (distance <= 10.0) {
        return true;
    }
    
    // 检查箭头区域
    double angle = std::atan2(endPoint.y() - startPoint.y(), endPoint.x() - startPoint.x());
    double arrowSize = 15;
    QPointF arrowP1 = endPoint - QPointF(std::cos(angle - M_PI / 6) * arrowSize,
                                         std::sin(angle - M_PI / 6) * arrowSize);
    QPointF arrowP2 = endPoint - QPointF(std::cos(angle + M_PI / 6) * arrowSize,
                                         std::sin(angle + M_PI / 6) * arrowSize);
    QPolygonF arrowHead;
    arrowHead << endPoint << arrowP1 << arrowP2;
    return arrowHead.containsPoint(point, Qt::OddEvenFill);
}

QString Vector::typeString() const {
    return "Vector";
}

void Vector::rotate(qreal angle, const QPointF& centerPoint) {
    Drawable::rotate(angle, centerPoint);
    
    // 围绕中心点旋转矢量
    QTransform t;
    t.translate(centerPoint.x(), centerPoint.y());
    t.rotate(qRadiansToDegrees(angle));
    t.translate(-centerPoint.x(), -centerPoint.y());
    startPoint = t.map(startPoint);
    endPoint = t.map(endPoint);
}

void Vector::scale(qreal factor, const QPointF& center) {
    // 矢量缩放：围绕中心缩放
    QPointF vecCenter = (startPoint + endPoint) / 2;
    QPointF p1 = startPoint - vecCenter;
    QPointF p2 = endPoint - vecCenter;
    startPoint = vecCenter + p1 * factor;
    endPoint = vecCenter + p2 * factor;
}

void Vector::calculateVector() {
    vector = QVector2D(endPoint - startPoint);
    magnitude = vector.length();
}

Vector::Components Vector::getOrthogonalComponents() const {
    Components comps;
    
    // X分量（水平分量）
    comps.xComponent = QVector2D(vector.x(), 0);
    comps.xStart = QVector2D(startPoint);
    
    // Y分量（垂直分量）
    comps.yComponent = QVector2D(0, vector.y());
    comps.yStart = QVector2D(startPoint.x() + vector.x(), startPoint.y());
    
    return comps;
}

void Vector::attachToShape(ShapePtr shape, const QPointF& point) {
    attachedShape = shape;
    attachmentPoint = point;
    isAttachedToShape = true;
}

void Vector::updateAttachment(const QPointF& delta) {
    if (isAttachedToShape && attachedShape) {
        attachmentPoint += delta;
    }
}

// ========== 三力平衡计算 ==========

QVector2D Vector::calculateEquilibrium(const QVector2D& force1, const QVector2D& force2) {
    return -(force1 + force2);
}

bool Vector::isEquilibrium(const QVector2D& force1, const QVector2D& force2, const QVector2D& force3, qreal tolerance) {
    QVector2D sum = force1 + force2 + force3;
    return sum.length() < tolerance;
}