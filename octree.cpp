/**
 * 🎮 八叉树 (Octree)
 * 
 * 3D空间划分算法
 * 处理问题：3D场景中快速查找附近物体
 * 
 * 编译: g++ -O2 -o octree octree.cpp
 * 运行: ./octree
 */

#include <iostream>
#include <vector>
#include <cmath>

#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

struct Vec3 {
    double x, y, z;
    Vec3(double x_=0, double y_=0, double z_=0) : x(x_), y(y_), z(z_) {}
};

struct BoundingBox {
    Vec3 center;
    double halfSize;
    
    BoundingBox(Vec3 c, double h) : center(c), halfSize(h) {}
    
    bool contains(const Vec3& p) const {
        return std::abs(p.x - center.x) <= halfSize &&
               std::abs(p.y - center.y) <= halfSize &&
               std::abs(p.z - center.z) <= halfSize;
    }
    
    bool intersects(const BoundingBox& other) const {
        return std::abs(center.x - other.center.x) <= halfSize + other.halfSize &&
               std::abs(center.y - other.center.y) <= halfSize + other.halfSize &&
               std::abs(center.z - other.center.z) <= halfSize + other.halfSize;
    }
};

struct Point3D {
    Vec3 position;
    int id;
    Point3D(Vec3 p, int i) : position(p), id(i) {}
};

class Octree {
public:
    BoundingBox boundary;
    int capacity;
    std::vector<Point3D*> points;
    bool divided = false;
    
    Octree* children[8] = {nullptr};
    
    Octree(BoundingBox b, int cap) : boundary(b), capacity(cap) {}
    
    void subdivide() {
        double h = boundary.halfSize / 2;
        Vec3 c = boundary.center;
        
        // 8个子节点
        children[0] = new Octree({{c.x - h, c.y - h, c.z - h}, h}, capacity);
        children[1] = new Octree({{c.x + h, c.y - h, c.z - h}, h}, capacity);
        children[2] = new Octree({{c.x - h, c.y + h, c.z - h}, h}, capacity);
        children[3] = new Octree({{c.x + h, c.y + h, c.z - h}, h}, capacity);
        children[4] = new Octree({{c.x - h, c.y - h, c.z + h}, h}, capacity);
        children[5] = new Octree({{c.x + h, c.y - h, c.z + h}, h}, capacity);
        children[6] = new Octree({{c.x - h, c.y + h, c.z + h}, h}, capacity);
        children[7] = new Octree({{c.x + h, c.y + h, c.z + h}, h}, capacity);
        
        divided = true;
    }
    
    bool insert(Point3D* p) {
        if (!boundary.contains(p->position)) return false;
        
        if (points.size() < capacity) {
            points.push_back(p);
            return true;
        }
        
        if (!divided) subdivide();
        
        for (int i = 0; i < 8; i++) {
            if (children[i]->insert(p)) return true;
        }
        
        return false;
    }
    
    std::vector<Point3D*> query(BoundingBox& range) {
        std::vector<Point3D*> result;
        
        if (!boundary.intersects(range)) return result;
        
        for (auto* p : points) {
            if (range.contains(p->position)) {
                result.push_back(p);
            }
        }
        
        if (divided) {
            for (int i = 0; i < 8; i++) {
                auto childPoints = children[i]->query(range);
                result.insert(result.end(), childPoints.begin(), childPoints.end());
            }
        }
        
        return result;
    }
    
    int countNodes() {
        int count = 1;
        if (divided) {
            for (int i = 0; i < 8; i++) {
                count += children[i]->countNodes();
            }
        }
        return count;
    }
    
    int countPoints() {
        int count = points.size();
        if (divided) {
            for (int i = 0; i < 8; i++) {
                count += children[i]->countPoints();
            }
        }
        return count;
    }
    
    void print(int depth = 0) {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "Node(" << boundary.center.x << "," 
                  << boundary.center.y << "," << boundary.center.z 
                  << " h=" << boundary.halfSize << ") ";
        std::cout << "Points: " << points.size();
        if (divided) std::cout << " [divided into 8]";
        std::cout << "\n";
        
        if (divided) {
            for (int i = 0; i < 8; i++) {
                children[i]->print(depth + 1);
            }
        }
    }
};

int main() {
    std::cout << "\n🎮 八叉树 (Octree)\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    // 创建八叉树 (中心在原点，半尺寸100)
    Octree octree({{0, 0, 0}, 100}, 4);
    
    // 插入随机点
    std::vector<Point3D> allPoints;
    srand(42);
    
    std::cout << BOLD << "插入100个随机3D点...\n" << RESET;
    for (int i = 0; i < 100; i++) {
        double x = (rand() % 200) - 100;
        double y = (rand() % 200) - 100;
        double z = (rand() % 200) - 100;
        
        allPoints.emplace_back(Vec3(x, y, z), i);
        octree.insert(&allPoints.back());
    }
    
    std::cout << "八叉树结构:\n";
    octree.print();
    
    // 统计
    std::cout << "\n" << BLUE << "══════════════════════════════════════════════════════\n" << RESET;
    std::cout << "统计:\n";
    std::cout << "  总节点数: " << octree.countNodes() << "\n";
    std::cout << "  总点数: " << octree.countPoints() << "\n";
    
    // 查询
    BoundingBox queryRange({{0, 0, 0}, 30});  // 中心30单位范围
    auto found = octree.query(queryRange);
    
    std::cout << "\n" << BOLD << "查询范围: 中心(0,0,0) 半径30\n" << RESET;
    std::cout << GREEN << "找到 " << found.size() << " 个点:\n" << RESET;
    
    for (auto* p : found) {
        std::cout << "  点" << p->id << ": (" 
                  << p->position.x << ", " 
                  << p->position.y << ", " 
                  << p->position.z << ")\n";
    }
    
    // 碰撞检测演示
    std::cout << "\n" << BOLD << "碰撞检测应用:\n" << RESET;
    std::cout << "假设每个点是一个物体，半径为5\n";
    
    BoundingBox playerRange({{10, 10, 10}, 10});
    auto nearby = octree.query(playerRange);
    
    std::cout << "玩家位置: (10, 10, 10)，检测半径: 10\n";
    std::cout << "附近物体数: " << nearby.size() << "\n";
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 八叉树核心：\n";
    std::cout << "  • 3D空间递归划分为8个子区域\n";
    std::cout << "  • 每个区域最多存N个点\n";
    std::cout << "  • 查询复杂度 O(log N)\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • 3D碰撞检测优化\n";
    std::cout << "  • 视锥剔除 (Frustum Culling)\n";
    std::cout << "  • 地形LOD\n";
    std::cout << "  • 光线追踪加速\n";
    std::cout << "  • 3D粒子系统\n";
    std::cout << "  • 场景管理\n";
    
    return 0;
}
