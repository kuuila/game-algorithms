/**
 * 🎮 对象池 (Object Pool)
 * 
 * 游戏开发中最常用的性能优化技术
 * 处理问题：频繁创建/销毁游戏对象的性能问题
 * 
 * 编译: g++ -O2 -o objectpool objectpool.cpp
 * 运行: ./objectpool
 */

#include <iostream>
#include <vector>
#include <queue>
#include <chrono>
#include <memory>
#include <random>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

// 游戏对象基类
class GameObject {
public:
    int id;
    bool active = false;
    int lifetime = 0;
    
    virtual void update() {}
    virtual void render() {}
    virtual ~GameObject() {}
};

// 子弹
class Bullet : public GameObject {
public:
    double x, y;
    double vx, vy;
    
    void activate(double nx, double ny, double nvx, double nvy) {
        id = rand() % 10000;
        active = true;
        x = nx; y = ny;
        vx = nvx; vy = nvy;
        lifetime = 100;
    }
    
    void update() override {
        if (!active) return;
        x += vx;
        y += vy;
        lifetime--;
        if (lifetime <= 0) active = false;
    }
};

// 对象池
template<typename T>
class ObjectPool {
private:
    std::vector<T*> pool;
    std::queue<int> available;
    int maxSize;
    int activeCount = 0;
    
public:
    ObjectPool(int size) : maxSize(size) {
        for (int i = 0; i < size; i++) {
            pool.push_back(new T());
            available.push(i);
        }
    }
    
    ~ObjectPool() {
        for (auto* obj : pool) {
            delete obj;
        }
    }
    
    // 获取对象
    T* acquire() {
        if (available.empty()) {
            return nullptr;  // 池已满
        }
        
        int idx = available.front();
        available.pop();
        activeCount++;
        
        pool[idx]->active = true;
        return pool[idx];
    }
    
    // 归还对象
    void release(T* obj) {
        obj->active = false;
        // 找到对象的索引
        for (int i = 0; i < maxSize; i++) {
            if (pool[i] == obj) {
                available.push(i);
                activeCount--;
                break;
            }
        }
    }
    
    // 更新所有活动对象
    void updateAll() {
        for (auto* obj : pool) {
            if (obj->active) {
                obj->update();
            }
        }
    }
    
    void printStats() {
        std::cout << "对象池: " << activeCount << "/" << maxSize 
                  << " 活动, " << available.size() << " 可用\n";
    }
};

// 普通new/delete方式对比
class Benchmark {
public:
    static void testNewDelete(int count) {
        auto start = std::chrono::high_resolution_clock::now();
        
        std::vector<Bullet*> bullets;
        for (int i = 0; i < count; i++) {
            Bullet* b = new Bullet();
            b->activate(0, 0, 1, 1);
            bullets.push_back(b);
        }
        
        for (auto* b : bullets) {
            delete b;
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        std::cout << "new/delete: " << duration.count() << " μs\n";
    }
    
    static void testObjectPool(int count) {
        ObjectPool<Bullet> pool(count);
        
        auto start = std::chrono::high_resolution_clock::now();
        
        std::vector<Bullet*> bullets;
        for (int i = 0; i < count; i++) {
            Bullet* b = pool.acquire();
            if (b) {
                b->activate(0, 0, 1, 1);
                bullets.push_back(b);
            }
        }
        
        for (auto* b : bullets) {
            pool.release(b);
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        std::cout << "对象池:   " << duration.count() << " μs\n";
    }
};

int main() {
    std::cout << "\n🎮 对象池 (Object Pool)\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    // 演示对象池
    ObjectPool<Bullet> pool(10);
    
    std::cout << BOLD << "对象池演示:\n" << RESET;
    std::cout << "初始状态:\n";
    pool.printStats();
    
    // 发射5颗子弹
    std::cout << "\n发射5颗子弹:\n";
    std::vector<Bullet*> activeBullets;
    for (int i = 0; i < 5; i++) {
        Bullet* b = pool.acquire();
        if (b) {
            b->activate(i * 10, 0, 1, 0.5);
            activeBullets.push_back(b);
            std::cout << "  子弹" << i << " 激活 (ID: " << b->id << ")\n";
        }
    }
    pool.printStats();
    
    // 更新
    std::cout << "\n更新3帧:\n";
    for (int f = 0; f < 3; f++) {
        pool.updateAll();
        std::cout << "  帧" << f << ": ";
        for (auto* b : activeBullets) {
            if (b->active) {
                std::cout << "(" << b->x << "," << b->y << ") ";
            }
        }
        std::cout << "\n";
    }
    
    // 回收
    std::cout << "\n回收所有子弹:\n";
    for (auto* b : activeBullets) {
        pool.release(b);
    }
    pool.printStats();
    
    // 性能对比
    std::cout << "\n" << BOLD << "性能对比 (10000次创建/销毁):\n" << RESET;
    
    std::cout << YELLOW << "创建+销毁 10000 个对象:\n" << RESET;
    Benchmark::testNewDelete(10000);
    Benchmark::testObjectPool(10000);
    
    // 内存碎片演示
    std::cout << "\n" << BOLD << "内存状态:\n" << RESET;
    std::cout << "对象池: 预先分配的固定内存块\n";
    std::cout << "  ✓ 无内存碎片\n";
    std::cout << "  ✓ 无频繁的 malloc/free\n";
    std::cout << "  ✓ 缓存友好\n";
    std::cout << "new/delete: 每次从堆分配\n";
    std::cout << "  ✗ 内存碎片\n";
    std::cout << "  ✗ 分配开销大\n";
    std::cout << "  ✗ 缓存不友好\n";
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 对象池核心：\n";
    std::cout << "  • 预分配对象，避免频繁new/delete\n";
    std::cout << "  • 复用对象，减少GC压力\n";
    std::cout << "  • 固定内存，缓存友好\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • 子弹/箭矢\n";
    std::cout << "  • 粒子系统\n";
    std::cout << "  • 敌人生成\n";
    std::cout << "  • UI元素\n";
    std::cout << "  • 网络消息\n";
    
    return 0;
}
