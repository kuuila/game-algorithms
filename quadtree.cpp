/**
 * 🎮 四叉树 (Quadtree)
 * 
 * 经典的空间划分算法
 * 处理问题：2D空间中快速查找附近的物体
 * 
 * 编译: g++ -O2 -o quadtree quadtree.cpp
 * 运行: ./quadtree
 */

#include <iostream>
#include <vector>
#include <cmath>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define BLUE "\033[34m"
#define RESET "\033[0m"

struct Point {
    double x, y;
    int id;
    Point(double x_, double y_, int id_) : x(x_), y(y_), id(id_) {}
};

struct Rect {
    double x, y, w, h;  // 左上角和宽高
    
    bool contains(Point* p) {
        return p->x >= x && p->x < x + w &&
               p->y >= y && p->y < y + h;
    }
    
    bool intersects(Rect& other) {
        return !(other.x > x + w || other.x + other.w < x ||
                 other.y > y + h || other.y + other.h < y);
    }
};

class QuadTree {
public:
    Rect boundary;
    int capacity;
    std::vector<Point*> points;
    bool divided = false;
    
    QuadTree* northwest = nullptr;
    QuadTree* northeast = nullptr;
    QuadTree* southwest = nullptr;
    QuadTree* southeast = nullptr;
    
    QuadTree(Rect b, int cap) : boundary(b), capacity(cap) {}
    
    void subdivide() {
        double x = boundary.x;
        double y = boundary.y;
        double w = boundary.w / 2;
        double h = boundary.h / 2;
        
        northwest = new QuadTree({x, y, w, h}, capacity);
        northeast = new QuadTree({x + w, y, w, h}, capacity);
        southwest = new QuadTree({x, y + h, w, h}, capacity);
        southeast = new QuadTree({x + w, y + h, w, h}, capacity);
        
        divided = true;
    }
    
    bool insert(Point* p) {
        if (!boundary.contains(p)) return false;
        
        if (points.size() < capacity) {
            points.push_back(p);
            return true;
        }
        
        if (!divided) subdivide();
        
        if (northeast->insert(p)) return true;
        if (northwest->insert(p)) return true;
        if (southeast->insert(p)) return true;
        if (southwest->insert(p)) return true;
        
        return false;
    }
    
    std::vector<Point*> query(Rect& range) {
        std::vector<Point*> result;
        
        if (!boundary.intersects(range)) {
            return result;
        }
        
        for (Point* p : points) {
            if (range.contains(p)) {
                result.push_back(p);
            }
        }
        
        if (divided) {
            auto n = northwest->query(range);
            result.insert(result.end(), n.begin(), n.end());
            
            n = northeast->query(range);
            result.insert(result.end(), n.begin(), n.end());
            
            n = southwest->query(range);
            result.insert(result.end(), n.begin(), n.end());
            
            n = southeast->query(range);
            result.insert(result.end(), n.begin(), n.end());
        }
        
        return result;
    }
    
    void print(int depth = 0) {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "Rect(" << boundary.x << "," << boundary.y 
                  << "," << boundary.w << "," << boundary.h << ") ";
        std::cout << "Points: " << points.size();
        if (divided) std::cout << " [divided]";
        std::cout << "\n";
        
        if (divided) {
            northwest->print(depth + 1);
            northeast->print(depth + 1);
            southwest->print(depth + 1);
            southeast->print(depth + 1);
        }
    }
};

int main() {
    std::cout << "\n🎮 四叉树 (Quadtree)\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    // 创建四叉树
    QuadTree qt({0, 0, 100, 100}, 4);
    
    // 插入100个随机点
    srand(42);
    std::vector<Point> allPoints;
    
    std::cout << "插入100个随机点...\n";
    for (int i = 0; i < 100; i++) {
        double x = rand() % 100;
        double y = rand() % 100;
        allPoints.emplace_back(x, y, i);
        qt.insert(&allPoints.back());
    }
    
    std::cout << "四叉树结构:\n";
    qt.print();
    
    // 查询区域
    std::cout << "\n" << BLUE << "══════════════════════════════════════════════════════\n" << RESET;
    
    Rect queryRange = {20, 20, 30, 30};  // 查询 [20,50] x [20,50]
    auto found = qt.query(queryRange);
    
    std::cout << "查询范围: x=[" << queryRange.x << "," 
              << queryRange.x + queryRange.w << "] ";
    std::cout << "y=[" << queryRange.y << "," 
              << queryRange.y + queryRange.h << "]\n";
    std::cout << GREEN << "找到 " << found.size() << " 个点:\n" << RESET;
    
    for (auto* p : found) {
        std::cout << "  点" << p->id << ": (" << p->x << ", " << p->y << ")\n";
    }
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 四叉树核心：\n";
    std::cout << "  • 空间递归划分为4个子区域\n";
    std::cout << "  • 每个区域最多存N个点\n";
    std::cout << "  • 超出的点继续划分\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • 碰撞检测优化\n";
    std::cout << "  • 视锥剔除 (Frustum Culling)\n";
    std::cout << "  • 地图物体查询\n";
    std::cout << "  • 鼠标选择物体\n";
    std::cout << "  • 粒子系统\n";
    
    return 0;
}
