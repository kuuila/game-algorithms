/**
 * 🎮 AABB 碰撞检测
 * 
 * 轴对齐包围盒 - 最常用的碰撞检测
 * 处理问题：快速检测两个矩形/立方体是否重叠
 * 
 * 编译: g++ -O2 -o aabb aabb.cpp
 * 运行: ./aabb
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <iomanip>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

struct AABB {
    double x, y;      // 左上角
    double w, h;      // 宽高
    
    AABB(double x_=0, double y_=0, double w_=0, double h_=0)
        : x(x_), y(y_), w(w_), h(h_) {}
    
    double centerX() const { return x + w * 0.5; }
    double centerY() const { return y + h * 0.5; }
    
    double left() const { return x; }
    double right() const { return x + w; }
    double top() const { return y; }
    double bottom() const { return y + h; }
    
    // AABB 碰撞检测
    bool intersects(const AABB& other) const {
        return !(right() < other.left() ||
                 left() > other.right() ||
                 bottom() < other.top() ||
                 top() > other.bottom());
    }
    
    // 检测并返回重叠区域
    AABB overlap(const AABB& other) const {
        if (!intersects(other)) return AABB();
        
        double ox = std::max(left(), other.left());
        double oy = std::max(top(), other.top());
        double ow = std::min(right(), other.right()) - ox;
        double oh = std::min(bottom(), other.bottom()) - oy;
        
        return AABB(ox, oy, ow, oh);
    }
    
    // 检测点是否在盒子内
    bool contains(double px, double py) const {
        return px >= left() && px <= right() &&
               py >= top() && py <= bottom();
    }
    
    // 扩展盒子
    void expand(double margin) {
        x -= margin;
        y -= margin;
        w += margin * 2;
        h += margin * 2;
    }
    
    void print() const {
        std::cout << "AABB(" << x << "," << y 
                  << "," << w << "," << h << ")";
    }
};

void drawAABB(const AABB& box, char c = '█') {
    const int W = 40, H = 20;
    char canvas[H][W] = {};
    
    // 绘制所有AABB
    auto draw = [&](const AABB& b, char ch) {
        int x1 = (int)(b.x * W / 40);
        int y1 = (int)(b.y * H / 20);
        int x2 = (int)((b.x + b.w) * W / 40);
        int y2 = (int)((b.y + b.h) * H / 20);
        
        for (int y = std::max(0, y1); y < std::min(H, y2); y++) {
            for (int x = std::max(0, x1); x < std::min(W, x2); x++) {
                canvas[y][x] = ch;
            }
        }
    };
    
    draw(box, c);
    
    // 渲染
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            std::cout << (canvas[y][x] ? canvas[y][x] : ' ');
        }
        std::cout << "\n";
    }
}

int main() {
    std::cout << "\n🎮 AABB 碰撞检测\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    // 测试1: 经典碰撞
    std::cout << BOLD << "测试1: 经典碰撞\n" << RESET;
    AABB box1(5, 5, 10, 8);
    AABB box2(10, 8, 10, 8);
    
    std::cout << "盒子1: "; box1.print(); std::cout << "\n";
    std::cout << "盒子2: "; box2.print(); std::cout << "\n";
    std::cout << "碰撞: ";
    if (box1.intersects(box2)) {
        std::cout << GREEN << "✅ 是\n" << RESET;
        
        AABB ov = box1.overlap(box2);
        std::cout << "重叠区域: "; ov.print(); std::cout << "\n";
    } else {
        std::cout << RED << "❌ 否\n" << RESET;
    }
    
    // 测试2: 分离
    std::cout << "\n" << BOLD << "测试2: 分离\n" << RESET;
    AABB box3(5, 5, 5, 5);
    AABB box4(20, 20, 5, 5);
    
    std::cout << "盒子1: "; box3.print(); std::cout << "\n";
    std::cout << "盒子2: "; box4.print(); std::cout << "\n";
    std::cout << "碰撞: ";
    if (box3.intersects(box4)) {
        std::cout << GREEN << "✅ 是\n" << RESET;
    } else {
        std::cout << RED << "❌ 否\n" << RESET;
    }
    
    // 测试3: 接触
    std::cout << "\n" << BOLD << "测试3: 边缘接触\n" << RESET;
    AABB box5(5, 5, 10, 10);
    AABB box6(15, 5, 10, 10);
    
    std::cout << "盒子1: "; box5.print(); std::cout << "\n";
    std::cout << "盒子2: "; box6.print(); std::cout << "\n";
    std::cout << "碰撞: ";
    if (box5.intersects(box6)) {
        std::cout << GREEN << "✅ 是\n" << RESET;
    } else {
        std::cout << RED << "❌ 否\n" << RESET;
    }
    
    // 测试4: 100个随机盒子
    std::cout << "\n" << BOLD << "测试4: 100个随机盒子碰撞统计\n" << RESET;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0, 30);
    
    std::vector<AABB> boxes;
    for (int i = 0; i < 100; i++) {
        boxes.emplace_back(dis(gen), dis(gen), 
                        dis(gen)/2 + 2, dis(gen)/2 + 2);
    }
    
    int collisionCount = 0;
    int checks = 0;
    for (int i = 0; i < 100; i++) {
        for (int j = i + 1; j < 100; j++) {
            checks++;
            if (boxes[i].intersects(boxes[j])) {
                collisionCount++;
            }
        }
    }
    
    std::cout << "总检测次数: " << checks << "\n";
    std::cout << "发生碰撞: " << RED << collisionCount << RESET << " 次\n";
    std::cout << "碰撞率: " << std::fixed << std::setprecision(2)
              << (double)collisionCount / checks * 100 << "%\n";
    
    // 测试5: 点包含
    std::cout << "\n" << BOLD << "测试5: 点包含检测\n" << RESET;
    AABB testBox(10, 10, 20, 15);
    double testPoints[][2] = {{15, 15}, {5, 5}, {30, 25}, {10, 25}};
    const char* results[] = {"✅ 在内", "❌ 在外"};
    
    for (int i = 0; i < 4; i++) {
        bool inside = testBox.contains(testPoints[i][0], testPoints[i][1]);
        std::cout << "  点(" << testPoints[i][0] << "," << testPoints[i][1] << "): "
                  << (inside ? GREEN : RED) 
                  << (inside ? "在盒子内" : "在盒子外") 
                  << RESET << "\n";
    }
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 AABB 核心：\n";
    std::cout << "  • 最快的碰撞检测算法 O(1)\n";
    std::cout << "  • 只需比较6个数 (x, y, x+w, y+h)\n";
    std::cout << "  • 游戏中最常用的粗略碰撞检测\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • 视锥剔除 (Frustum Culling)\n";
    std::cout << "  • 粗略碰撞检测 (Broad Phase)\n";
    std::cout << "  • UI 元素检测\n";
    std::cout << "  • 物体包围盒\n";
    std::cout << "  • 鼠标拾取\n";
    
    return 0;
}
