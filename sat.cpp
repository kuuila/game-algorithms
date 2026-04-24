/**
 * 🎮 SAT 分离轴定理
 * 
 * 凸多边形碰撞检测
 * 处理问题：精确的2D形状碰撞检测
 * 
 * 编译: g++ -O2 -o sat sat.cpp
 * 运行: ./sat
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

struct Vec2 {
    double x, y;
    Vec2(double x_=0, double y_=0) : x(x_), y(y_) {}
    
    Vec2 operator-(const Vec2& other) const {
        return Vec2(x - other.x, y - other.y);
    }
    
    Vec2 operator+(const Vec2& other) const {
        return Vec2(x + other.x, y + other.y);
    }
    
    Vec2 operator*(double s) const {
        return Vec2(x * s, y * s);
    }
    
    double dot(const Vec2& other) const {
        return x * other.x + y * other.y;
    }
    
    double length() const {
        return std::sqrt(x * x + y * y);
    }
    
    Vec2 normalize() const {
        double len = length();
        if (len == 0) return Vec2(0, 0);
        return Vec2(x / len, y / len);
    }
};

struct Polygon {
    std::vector<Vec2> vertices;  // 逆时针
    
    void addVertex(double x, double y) {
        vertices.emplace_back(x, y);
    }
    
    std::vector<Vec2> getEdges() const {
        std::vector<Vec2> edges;
        for (size_t i = 0; i < vertices.size(); i++) {
            Vec2 a = vertices[i];
            Vec2 b = vertices[(i + 1) % vertices.size()];
            edges.push_back(b - a);
        }
        return edges;
    }
    
    std::vector<Vec2> getAxes() const {
        std::vector<Vec2> axes;
        auto edges = getEdges();
        for (auto& e : edges) {
            // 法线 = 边的垂线
            Vec2 normal(-e.y, e.x);
            axes.push_back(normal.normalize());
        }
        return axes;
    }
};

struct Projection {
    double min, max;
    
    Projection(double m=0, double M=0) : min(m), max(M) {}
    
    bool overlaps(const Projection& other) const {
        return !(max < other.min || min > other.max);
    }
};

Projection project(const Polygon& poly, const Vec2& axis) {
    double min = std::numeric_limits<double>::infinity();
    double max = -std::numeric_limits<double>::infinity();
    
    for (auto& v : poly.vertices) {
        double p = v.dot(axis);
        min = std::min(min, p);
        max = std::max(max, p);
    }
    
    return Projection(min, max);
}

bool checkOverlap(const Polygon& a, const Polygon& b) {
    // 获取所有轴
    std::vector<Vec2> axes = a.getAxes();
    auto bAxes = b.getAxes();
    axes.insert(axes.end(), bAxes.begin(), bAxes.end());
    
    // 对每个轴做投影
    for (auto& axis : axes) {
        Projection p1 = project(a, axis);
        Projection p2 = project(b, axis);
        
        if (!p1.overlaps(p2)) {
            return false;  // 分离轴存在，无碰撞
        }
    }
    
    return true;  // 无分离轴，有碰撞
}

int main() {
    std::cout << "\n🎮 SAT 分离轴定理\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    // 创建两个凸多边形
    Polygon box1;
    box1.addVertex(0, 0);
    box1.addVertex(10, 0);
    box1.addVertex(10, 8);
    box1.addVertex(0, 8);
    
    Polygon box2;
    box2.addVertex(6, 4);
    box2.addVertex(18, 4);
    box2.addVertex(18, 12);
    box2.addVertex(6, 12);
    
    std::cout << "多边形1 (矩形):\n";
    std::cout << "  顶点: ";
    for (auto& v : box1.vertices) {
        std::cout << "(" << v.x << "," << v.y << ") ";
    }
    std::cout << "\n\n";
    
    std::cout << "多边形2 (矩形):\n";
    std::cout << "  顶点: ";
    for (auto& v : box2.vertices) {
        std::cout << "(" << v.x << "," << v.y << ") ";
    }
    std::cout << "\n\n";
    
    // 检测碰撞
    bool collision = checkOverlap(box1, box2);
    
    std::cout << "══════════════════════════════════════════════════════\n";
    std::cout << "碰撞检测结果: ";
    if (collision) {
        std::cout << GREEN << "✅ 碰撞！" << RESET << "\n";
    } else {
        std::cout << RED << "❌ 无碰撞" << RESET << "\n";
    }
    
    // 测试2: 分离的多边形
    Polygon box3;
    box3.addVertex(30, 20);
    box3.addVertex(40, 20);
    box3.addVertex(40, 28);
    box3.addVertex(30, 28);
    
    std::cout << "\n测试2: 分离的多边形\n";
    bool collision2 = checkOverlap(box1, box3);
    std::cout << "结果: ";
    if (collision2) {
        std::cout << GREEN << "✅ 碰撞！" << RESET << "\n";
    } else {
        std::cout << RED << "❌ 无碰撞" << RESET << "\n";
    }
    
    // 测试3: 旋转的三角形
    std::cout << "\n测试3: 旋转的三角形\n";
    Polygon tri;
    tri.addVertex(5, 3);
    tri.addVertex(15, 3);
    tri.addVertex(10, 13);
    
    bool collision3 = checkOverlap(box1, tri);
    std::cout << "三角形 vs 矩形: ";
    if (collision3) {
        std::cout << GREEN << "✅ 碰撞！" << RESET << "\n";
    } else {
        std::cout << RED << "❌ 无碰撞" << RESET << "\n";
    }
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 SAT 核心原理：\n";
    std::cout << "  • 如果存在一个轴，两个形状的投影不重叠\n";
    std::cout << "  • 则两个形状未碰撞（分离轴定理）\n";
    std::cout << "  • 只需检测所有边的法线轴\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • 精确2D碰撞检测\n";
    std::cout << "  • 平台跳跃游戏地形\n";
    std::cout << "  • 物理引擎形状检测\n";
    std::cout << "  • 射击游戏子弹检测\n";
    
    return 0;
}
