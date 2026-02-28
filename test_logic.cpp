#include <iostream>
#include <cassert>
#include <cmath>

// 简化的数据结构测试
struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}
};

struct Rect {
    double x, y, width, height;
    Rect(double x = 0, double y = 0, double w = 0, double h = 0) 
        : x(x), y(y), width(w), height(h) {}
    
    bool contains(const Point& p) const {
        return p.x >= x && p.x <= x + width && 
               p.y >= y && p.y <= y + height;
    }
    
    bool intersects(const Rect& other) const {
        return !(x + width < other.x || other.x + other.width < x ||
                 y + height < other.y || other.y + other.height < y);
    }
    
    Rect normalized() const {
        Rect result = *this;
        if (result.width < 0) {
            result.x += result.width;
            result.width = -result.width;
        }
        if (result.height < 0) {
            result.y += result.height;
            result.height = -result.height;
        }
        return result;
    }
};

// 测试 Rect 类
void testRect() {
    std::cout << "测试 Rect 类..." << std::endl;
    
    Rect r(10, 10, 100, 100);
    
    // 测试 contains
    assert(r.contains(Point(50, 50)));
    assert(r.contains(Point(10, 10)));
    assert(r.contains(Point(110, 110)));
    assert(!r.contains(Point(5, 5)));
    assert(!r.contains(Point(115, 115)));
    std::cout << "  ✓ contains 测试通过" << std::endl;
    
    // 测试 intersects
    Rect r1(10, 10, 100, 100);
    Rect r2(50, 50, 100, 100);
    Rect r3(200, 200, 100, 100);
    
    assert(r1.intersects(r2));
    assert(!r1.intersects(r3));
    std::cout << "  ✓ intersects 测试通过" << std::endl;
    
    // 测试 normalized
    Rect r4(10, 10, -100, -100);
    Rect r4Normalized = r4.normalized();
    assert(r4Normalized.x == -90);
    assert(r4Normalized.y == -90);
    assert(r4Normalized.width == 100);
    assert(r4Normalized.height == 100);
    std::cout << "  ✓ normalized 测试通过" << std::endl;
}

// 测试数学函数
void testMath() {
    std::cout << "测试数学函数..." << std::endl;
    
    Point p1(0, 0);
    Point p2(3, 4);
    
    // 计算距离
    double distance = std::sqrt(std::pow(p2.x - p1.x, 2) + std::pow(p2.y - p1.y, 2));
    assert(std::abs(distance - 5.0) < 0.001);
    std::cout << "  ✓ 距离计算测试通过" << std::endl;
    
    // 计算角度
    double angle = std::atan2(p2.y - p1.y, p2.x - p1.x);
    assert(std::abs(angle - 0.927295) < 0.001);
    std::cout << "  ✓ 角度计算测试通过" << std::endl;
}

// 测试边界情况
void testEdgeCases() {
    std::cout << "测试边界情况..." << std::endl;
    
    // 空矩形
    Rect emptyRect(10, 10, 0, 0);
    assert(emptyRect.contains(Point(10, 10)));
    assert(!emptyRect.contains(Point(11, 10)));
    std::cout << "  ✓ 空矩形测试通过" << std::endl;
    
    // 负数矩形
    Rect negativeRect(100, 100, -50, -50);
    Rect normalized = negativeRect.normalized();
    assert(normalized.x == 50);
    assert(normalized.y == 50);
    assert(normalized.width == 50);
    assert(normalized.height == 50);
    std::cout << "  ✓ 负数矩形测试通过" << std::endl;
    
    // 相交边界
    Rect r1(10, 10, 100, 100);
    Rect r2(110, 110, 100, 100);
    assert(r1.intersects(r2)); // 边界相交
    std::cout << "  ✓ 相交边界测试通过" << std::endl;
}

// 测试复制粘贴逻辑
void testCopyPasteLogic() {
    std::cout << "测试复制粘贴逻辑..." << std::endl;
    
    // 模拟选择区域
    Rect selection(50, 50, 100, 100);
    
    // 模拟内容
    struct Content {
        Rect bounds;
        bool selected;
        
        Content(double x, double y, double w, double h) 
            : bounds(x, y, w, h), selected(false) {}
    };
    
    Content content1(60, 60, 50, 50);
    Content content2(200, 200, 50, 50);
    
    // 检查是否在选择区域内
    content1.selected = selection.intersects(content1.bounds);
    content2.selected = selection.intersects(content2.bounds);
    
    assert(content1.selected);
    assert(!content2.selected);
    std::cout << "  ✓ 选择逻辑测试通过" << std::endl;
    
    // 模拟粘贴位置转换
    Point originalPos(75, 75);
    Point pastePos(300, 300);
    Point offset(pastePos.x - originalPos.x, pastePos.y - originalPos.y);
    
    assert(offset.x == 225);
    assert(offset.y == 225);
    std::cout << "  ✓ 粘贴位置转换测试通过" << std::endl;
}

int main() {
    std::cout << "========== 开始逻辑测试 ==========" << std::endl;
    std::cout << std::endl;
    
    try {
        testRect();
        std::cout << std::endl;
        
        testMath();
        std::cout << std::endl;
        
        testEdgeCases();
        std::cout << std::endl;
        
        testCopyPasteLogic();
        std::cout << std::endl;
        
        std::cout << "========== 所有测试通过 ==========" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "测试失败: " << e.what() << std::endl;
        return 1;
    }
}