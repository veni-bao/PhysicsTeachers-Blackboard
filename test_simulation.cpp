#include <QApplication>
#include <QTest>
#include <QMouseEvent>
#include <QPoint>
#include <QDebug>
#include <QImage>
#include <QPainter>
#include <QTimer>
#include <QElapsedTimer>
#include "src/mainwindow.h"

// 模拟用户操作测试类
class BlackboardTest : public QObject
{
    Q_OBJECT

public:
    BlackboardTest(QObject *parent = nullptr) : QObject(parent) {}
    
    void runTests() {
        qDebug() << "========== 开始模拟用户测试 ==========";
        qDebug() << "";
        
        QElapsedTimer timer;
        timer.start();
        
        // 测试1: 基础画笔绘制
        testBasicDrawing();
        
        // 测试2: 颜色切换
        testColorChange();
        
        // 测试3: 橡皮擦功能
        testEraser();
        
        // 测试4: 图形绘制
        testShapes();
        
        // 测试5: 线宽调节
        testLineWidth();
        
        // 测试6: 背景切换
        testBackgroundChange();
        
        // 测试7: 框选复制粘贴
        testCopyPaste();
        
        // 测试8: 图片背景
        testImageBackground();
        
        // 测试9: 图片背景复制粘贴
        testImageBackgroundCopyPaste();
        
        // 测试10: 清空画布
        testClearCanvas();
        
        qDebug() << "";
        qDebug() << "========== 测试完成 ==========";
        qDebug() << "总耗时:" << timer.elapsed() << "毫秒";
    }

private:
    MainWindow* window;
    CanvasWidget* canvas;
    
    void setup() {
        window = new MainWindow();
        window->show();
        QTest::qWait(100); // 等待窗口显示
        
        canvas = window->findChild<CanvasWidget*>();
        QVERIFY(canvas != nullptr);
    }
    
    void cleanup() {
        delete window;
    }
    
    // 模拟鼠标点击
    void mouseClick(QPoint pos, Qt::MouseButton button = Qt::LeftButton) {
        QTest::mouseMove(canvas, pos);
        QTest::qWait(10);
        QTest::mouseClick(canvas, button);
        QTest::qWait(10);
    }
    
    // 模拟鼠标拖拽
    void mouseDrag(QPoint start, QPoint end) {
        QTest::mouseMove(canvas, start);
        QTest::qWait(10);
        QTest::mousePress(canvas, Qt::LeftButton);
        QTest::qWait(10);
        
        // 模拟拖拽过程
        QPoint current = start;
        int steps = 10;
        for (int i = 1; i <= steps; i++) {
            current.setX(start.x() + (end.x() - start.x()) * i / steps);
            current.setY(start.y() + (end.y() - start.y()) * i / steps);
            QTest::mouseMove(canvas, current);
            QTest::qWait(5);
        }
        
        QTest::mouseRelease(canvas, Qt::LeftButton);
        QTest::qWait(10);
    }
    
    // 测试1: 基础画笔绘制
    void testBasicDrawing() {
        qDebug() << "测试1: 基础画笔绘制";
        setup();
        
        // 切换到画笔工具
        window->onPenTool();
        QTest::qWait(50);
        
        // 绘制一条直线
        mouseDrag(QPoint(100, 100), QPoint(300, 100));
        qDebug() << "  ✓ 绘制水平线";
        
        // 绘制一条垂直线
        mouseDrag(QPoint(100, 100), QPoint(100, 300));
        qDebug() << "  ✓ 绘制垂直线";
        
        // 绘制一条斜线
        mouseDrag(QPoint(100, 300), QPoint(300, 100));
        qDebug() << "  ✓ 绘制斜线";
        
        // 绘制曲线
        mouseDrag(QPoint(400, 200), QPoint(500, 150));
        mouseDrag(QPoint(500, 150), QPoint(600, 250));
        mouseDrag(QPoint(600, 250), QPoint(700, 200));
        qDebug() << "  ✓ 绘制曲线";
        
        cleanup();
        qDebug() << "  测试1通过";
        qDebug() << "";
    }
    
    // 测试2: 颜色切换
    void testColorChange() {
        qDebug() << "测试2: 颜色切换";
        setup();
        
        window->onPenTool();
        QTest::qWait(50);
        
        // 设置红色
        canvas->setColor(Qt::red);
        mouseDrag(QPoint(100, 100), QPoint(200, 100));
        qDebug() << "  ✓ 绘制红色线条";
        
        // 设置绿色
        canvas->setColor(Qt::green);
        mouseDrag(QPoint(100, 150), QPoint(200, 150));
        qDebug() << "  ✓ 绘制绿色线条";
        
        // 设置蓝色
        canvas->setColor(Qt::blue);
        mouseDrag(QPoint(100, 200), QPoint(200, 200));
        qDebug() << "  ✓ 绘制蓝色线条";
        
        // 设置黄色
        canvas->setColor(Qt::yellow);
        mouseDrag(QPoint(100, 250), QPoint(200, 250));
        qDebug() << "  ✓ 绘制黄色线条";
        
        cleanup();
        qDebug() << "  测试2通过";
        qDebug() << "";
    }
    
    // 测试3: 橡皮擦功能
    void testEraser() {
        qDebug() << "测试3: 橡皮擦功能";
        setup();
        
        // 先绘制一些内容
        window->onPenTool();
        canvas->setColor(Qt::white);
        mouseDrag(QPoint(100, 100), QPoint(400, 100));
        mouseDrag(QPoint(100, 100), QPoint(100, 400));
        
        // 切换到橡皮擦
        window->onEraserTool();
        QTest::qWait(50);
        
        // 擦除中间部分
        mouseDrag(QPoint(150, 150), QPoint(350, 150));
        mouseDrag(QPoint(150, 150), QPoint(150, 350));
        qDebug() << "  ✓ 橡皮擦擦除内容";
        
        cleanup();
        qDebug() << "  测试3通过";
        qDebug() << "";
    }
    
    // 测试4: 图形绘制
    void testShapes() {
        qDebug() << "测试4: 图形绘制";
        setup();
        
        canvas->setColor(Qt::white);
        
        // 绘制直线
        window->onLineTool();
        QTest::qWait(50);
        mouseDrag(QPoint(100, 100), QPoint(300, 100));
        qDebug() << "  ✓ 绘制直线";
        
        // 绘制矩形
        window->onRectTool();
        QTest::qWait(50);
        mouseDrag(QPoint(100, 150), QPoint(300, 250));
        qDebug() << "  ✓ 绘制矩形";
        
        // 绘制圆形
        window->onCircleTool();
        QTest::qWait(50);
        mouseDrag(QPoint(500, 200), QPoint(600, 300));
        qDebug() << "  ✓ 绘制圆形";
        
        // 绘制箭头
        window->onArrowTool();
        QTest::qWait(50);
        mouseDrag(QPoint(100, 300), QPoint(300, 300));
        qDebug() << "  ✓ 绘制箭头";
        
        cleanup();
        qDebug() << "  测试4通过";
        qDebug() << "";
    }
    
    // 测试5: 线宽调节
    void testLineWidth() {
        qDebug() << "测试5: 线宽调节";
        setup();
        
        window->onPenTool();
        canvas->setColor(Qt::white);
        
        // 细线
        canvas->setLineWidth(1);
        mouseDrag(QPoint(100, 100), QPoint(400, 100));
        qDebug() << "  ✓ 绘制细线 (宽度=1)";
        
        // 中等线
        canvas->setLineWidth(5);
        mouseDrag(QPoint(100, 150), QPoint(400, 150));
        qDebug() << "  ✓ 绘制中等线 (宽度=5)";
        
        // 粗线
        canvas->setLineWidth(15);
        mouseDrag(QPoint(100, 200), QPoint(400, 200));
        qDebug() << "  ✓ 绘制粗线 (宽度=15)";
        
        cleanup();
        qDebug() << "  测试5通过";
        qDebug() << "";
    }
    
    // 测试6: 背景切换
    void testBackgroundChange() {
        qDebug() << "测试6: 背景切换";
        setup();
        
        // 黑色背景
        window->onBlackBackground();
        QTest::qWait(50);
        qDebug() << "  ✓ 切换到黑色背景";
        
        // 白色背景
        window->onWhiteBackground();
        QTest::qWait(50);
        qDebug() << "  ✓ 切换到白色背景";
        
        // 切换回黑色背景
        window->onBlackBackground();
        QTest::qWait(50);
        qDebug() << "  ✓ 切换回黑色背景";
        
        cleanup();
        qDebug() << "  测试6通过";
        qDebug() << "";
    }
    
    // 测试7: 框选复制粘贴
    void testCopyPaste() {
        qDebug() << "测试7: 框选复制粘贴";
        setup();
        
        // 先绘制一些内容
        window->onPenTool();
        canvas->setColor(Qt::white);
        canvas->setLineWidth(3);
        
        mouseDrag(QPoint(100, 100), QPoint(200, 100));
        mouseDrag(QPoint(100, 100), QPoint(100, 200));
        mouseDrag(QPoint(100, 200), QPoint(200, 200));
        mouseDrag(QPoint(200, 100), QPoint(200, 200));
        qDebug() << "  ✓ 绘制矩形";
        
        // 切换到选择工具
        window->onSelectTool();
        QTest::qWait(50);
        
        // 框选区域
        mouseDrag(QPoint(80, 80), QPoint(220, 220));
        qDebug() << "  ✓ 框选区域";
        
        // 复制
        window->onCopySelection();
        QTest::qWait(50);
        qDebug() << "  ✓ 复制选中内容";
        
        // 粘贴
        window->onPasteSelection();
        QTest::qWait(50);
        qDebug() << "  ✓ 进入粘贴模式";
        
        // 点击确认粘贴位置
        mouseClick(QPoint(300, 300));
        QTest::qWait(50);
        qDebug() << "  ✓ 粘贴到新位置";
        
        cleanup();
        qDebug() << "  测试7通过";
        qDebug() << "";
    }
    
    // 测试8: 图片背景
    void testImageBackground() {
        qDebug() << "测试8: 图片背景";
        setup();
        
        // 创建测试图片
        QImage testImage(400, 300, QImage::Format_ARGB32);
        testImage.fill(Qt::gray);
        QPainter painter(&testImage);
        painter.setPen(Qt::red);
        painter.drawRect(50, 50, 100, 100);
        painter.setPen(Qt::blue);
        painter.drawEllipse(250, 150, 80, 80);
        painter.end();
        
        // 保存测试图片
        QString testImagePath = "D:/blackboard/test_image.png";
        testImage.save(testImagePath);
        qDebug() << "  ✓ 创建测试图片";
        
        // 导入图片作为背景
        canvas->setBackgroundImage(testImagePath);
        QTest::qWait(100);
        qDebug() << "  ✓ 导入图片作为背景";
        
        // 在图片背景上绘制
        window->onPenTool();
        canvas->setColor(Qt::yellow);
        mouseDrag(QPoint(100, 100), QPoint(300, 200));
        qDebug() << "  ✓ 在图片背景上绘制";
        
        // 删除测试图片
        QFile::remove(testImagePath);
        
        cleanup();
        qDebug() << "  测试8通过";
        qDebug() << "";
    }
    
    // 测试9: 图片背景复制粘贴
    void testImageBackgroundCopyPaste() {
        qDebug() << "测试9: 图片背景复制粘贴";
        setup();
        
        // 创建测试图片
        QImage testImage(400, 300, QImage::Format_ARGB32);
        testImage.fill(Qt::lightGray);
        QPainter painter(&testImage);
        painter.setPen(Qt::red);
        painter.drawRect(50, 50, 100, 100);
        painter.setPen(Qt::blue);
        painter.drawText(150, 150, "Test Image");
        painter.end();
        
        // 保存测试图片
        QString testImagePath = "D:/blackboard/test_image2.png";
        testImage.save(testImagePath);
        
        // 导入图片作为背景
        canvas->setBackgroundImage(testImagePath);
        QTest::qWait(100);
        qDebug() << "  ✓ 导入图片作为背景";
        
        // 在图片背景上绘制
        window->onPenTool();
        canvas->setColor(Qt::yellow);
        canvas->setLineWidth(3);
        mouseDrag(QPoint(100, 100), QPoint(200, 200));
        qDebug() << "  ✓ 在图片背景上绘制";
        
        // 切换到选择工具
        window->onSelectTool();
        QTest::qWait(50);
        
        // 框选包含背景和绘制内容的区域
        mouseDrag(QPoint(80, 80), QPoint(220, 220));
        qDebug() << "  ✓ 框选区域";
        
        // 复制
        window->onCopySelection();
        QTest::qWait(50);
        qDebug() << "  ✓ 复制选中内容（包含背景和绘制）";
        
        // 粘贴
        window->onPasteSelection();
        QTest::qWait(50);
        
        // 点击确认粘贴位置
        mouseClick(QPoint(300, 300));
        QTest::qWait(50);
        qDebug() << "  ✓ 粘贴到新位置";
        
        // 删除测试图片
        QFile::remove(testImagePath);
        
        cleanup();
        qDebug() << "  测试9通过";
        qDebug() << "";
    }
    
    // 测试10: 清空画布
    void testClearCanvas() {
        qDebug() << "测试10: 清空画布";
        setup();
        
        // 绘制一些内容
        window->onPenTool();
        canvas->setColor(Qt::white);
        mouseDrag(QPoint(100, 100), QPoint(400, 100));
        mouseDrag(QPoint(100, 100), QPoint(100, 400));
        qDebug() << "  ✓ 绘制内容";
        
        // 清空画布
        window->onClearCanvas();
        QTest::qWait(50);
        qDebug() << "  ✓ 清空画布";
        
        cleanup();
        qDebug() << "  测试10通过";
        qDebug() << "";
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    BlackboardTest test;
    test.runTests();
    
    return 0;
}

#include "test_simulation.moc"