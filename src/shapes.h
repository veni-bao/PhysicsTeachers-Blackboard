#ifndef SHAPES_H
#define SHAPES_H

#include <QPen>
#include <QRectF>
#include <QLineF>
#include <QPointF>
#include <QPainterPath>
#include <QTransform>
#include <QVector2D>
#include <memory>

// 图形类型枚举
enum class ShapeType {
    Line,
    Rect,
    Circle,
    Arrow,
    Triangle,
    Image,
    Vector
};

// Drawable 基类 - 所有可绘制对象的基类
class Drawable {
public:
    Drawable();
    virtual ~Drawable();
    
    // 纯虚函数：绘制
    virtual void draw(QPainter& painter) const = 0;
    
    // 获取边界矩形
    virtual QRectF boundingRect() const = 0;
    
    // 获取控制点
    virtual QList<QPointF> getControlPoints() const = 0;
    
    // 移动
    virtual void move(const QPointF& delta) = 0;
    
    // 旋转
    virtual void rotate(qreal angle, const QPointF& center);
    
    // 缩放
    virtual void scale(qreal factor, const QPointF& center);
    
    // 获取旋转角度
    qreal rotationAngle() const { return m_rotationAngle; }
    
    // 设置旋转角度
    void setRotationAngle(qreal angle) { m_rotationAngle = angle; }
    
    // 获取位置（中心点）
    virtual QPointF position() const = 0;
    
    // 设置位置
    virtual void setPosition(const QPointF& pos) = 0;
    
    // 检查点是否在对象内
    virtual bool contains(const QPointF& point) const = 0;
    
    // 获取类型标识
    virtual QString typeString() const = 0;
    
    // 获取变换矩阵
    QTransform transform() const;
    
    // 应用变换
    void applyTransform(const QTransform& transform);
    
    // 获取画笔
    QPen pen() const { return m_pen; }
    void setPen(const QPen& pen) { m_pen = pen; }
    
    // 选中状态
    bool isSelected() const { return m_isSelected; }
    void setSelected(bool selected) { m_isSelected = selected; }
    
    // ID
    int id() const { return m_id; }
    void setId(int id) { m_id = id; }
    
protected:
    QPen m_pen;
    qreal m_rotationAngle;  // 旋转角度（弧度）
    bool m_isSelected;
    int m_id;
    
    static int nextId;
};

// 图形数据结构
class Shape : public Drawable {
public:
    ShapeType type;
    QRectF bounds;        // 边界矩形（避免与方法名冲突）
    QRectF originalBounds; // 原始边界矩形（用于旋转）
    QPointF rotationCenter; // 旋转中心
    QLineF line;          // for Line, Arrow
    QPointF center;       // for Circle
    qreal radius;         // for Circle
    QList<QPointF> trianglePoints;  // for Triangle
    QImage image;         // for Image
    
    Shape();
    Shape(ShapeType type);
    
    // 实现基类接口
    void draw(QPainter& painter) const override;
    QRectF boundingRect() const override;
    QList<QPointF> getControlPoints() const override;
    void move(const QPointF& delta) override;
    QPointF position() const override;
    void setPosition(const QPointF& pos) override;
    bool contains(const QPointF& point) const override;
    QString typeString() const override;
    
    // 调整大小
    void resize(int controlPointIndex, const QPointF& newPos);
    
    // 旋转（支持任意角度的矩形）
    void rotate(qreal angle, const QPointF& center) override;
    void rotateAroundPoint(qreal angle, const QPointF& rotationCenter, const QPointF& objectCenter);
    
    // 缩放
    void scale(qreal factor, const QPointF& center) override;
    
    // 图像操作
    void setImage(const QImage& img);
    QImage getImage() const;
};

// 笔画数据结构
class Stroke : public Drawable {
public:
    QPainterPath path;
    bool isEraser;
    
    Stroke();
    
    // 实现基类接口
    void draw(QPainter& painter) const override;
    QRectF boundingRect() const override;
    QList<QPointF> getControlPoints() const override;
    void move(const QPointF& delta) override;
    QPointF position() const override;
    void setPosition(const QPointF& pos) override;
    bool contains(const QPointF& point) const override;
    QString typeString() const override;
    
    // 旋转笔画
    void rotate(qreal angle, const QPointF& center) override;
    void rotateAroundPoint(qreal angle, const QPointF& rotationCenter, const QPointF& objectCenter);
};

// 矢量类 - 用于物理教学
class Vector : public Shape {
public:
    Vector();
    
    // 矢量属性
    QPointF startPoint;    // 起点
    QPointF endPoint;      // 终点
    QVector2D vector;      // 矢量值
    QString label;         // 标签（如 F, N, mg 等）
    QColor color;          // 矢量颜色
    qreal magnitude;       // 大小
    bool showComponents;   // 是否显示分量
    bool showLabel;        // 是否显示标签
    
    // 绑定到图形
    bool isAttachedToShape;
    std::shared_ptr<Shape> attachedShape;
    QPointF attachmentPoint;  // 在图形上的附着点
    
    // 重写基类方法
    void draw(QPainter& painter) const override;
    QRectF boundingRect() const override;
    QList<QPointF> getControlPoints() const override;
    void move(const QPointF& delta) override;
    QPointF position() const override;
    void setPosition(const QPointF& pos) override;
    bool contains(const QPointF& point) const override;
    QString typeString() const override;
    
    // 旋转
    void rotate(qreal angle, const QPointF& center) override;
    
    // 缩放
    void scale(qreal factor, const QPointF& center) override;
    
    // 矢量计算
    void calculateVector();
    QVector2D getVector() const { return vector; }
    qreal getMagnitude() const { return magnitude; }
    
    // 正交分解
    struct Components {
        QVector2D xComponent;  // X方向分量
        QVector2D yComponent;  // Y方向分量
        QVector2D xStart;      // X分量起点
        QVector2D yStart;      // Y分量起点
    };
    Components getOrthogonalComponents() const;
    
    // 三力平衡
    static QVector2D calculateEquilibrium(const QVector2D& force1, const QVector2D& force2);
    static bool isEquilibrium(const QVector2D& force1, const QVector2D& force2, const QVector2D& force3, qreal tolerance = 0.001);
    
    // 绑定到图形
    void attachToShape(std::shared_ptr<Shape> shape, const QPointF& point);
    void detachFromShape();
    
    // 更新附着点（当图形移动时）
    void updateAttachment(const QPointF& delta);
};

// 智能指针类型
using DrawablePtr = std::shared_ptr<Drawable>;
using ShapePtr = std::shared_ptr<Shape>;
using StrokePtr = std::shared_ptr<Stroke>;
using VectorPtr = std::shared_ptr<Vector>;

#endif // SHAPES_H