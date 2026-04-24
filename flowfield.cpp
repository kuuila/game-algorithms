/**
 * 🎮 Flow Field 寻路
 * 
 * RTS游戏大规模单位寻路
 * 处理问题：成百上千单位同时寻路
 * 
 * 编译: g++ -O2 -o flowfield flowfield.cpp
 * 运行: ./flowfield
 */

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <iomanip>

#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RED "\033[31m"
#define BLUE "\033[34m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

class FlowField {
public:
    int W, H;
    std::vector<std::vector<bool>> walls;
    std::vector<std::vector<int>> cost;       // 移动代价
    std::vector<std::vector<int>> integration; // 积分场
    std::vector<std::vector<std::pair<double,double>>> flow; // 流向
    
    FlowField(int w, int h) : W(w), H(h) {
        walls.resize(H, std::vector<bool>(W, false));
        cost.resize(H, std::vector<int>(W, 1));
        integration.resize(H, std::vector<int>(W, 999999));
        flow.resize(H, std::vector<std::pair<double,double>>(W, {0, 0}));
    }
    
    void setWall(int x, int y) {
        if (x >= 0 && x < W && y >= 0 && y < H) {
            walls[y][x] = true;
            cost[y][x] = 255;  // 不可通行
        }
    }
    
    void setGoal(int gx, int gy) {
        // 1. 计算代价场 (Dijkstra)
        std::queue<std::pair<int,int>> queue;
        
        integration[gy][gx] = 0;
        queue.push({gx, gy});
        
        while (!queue.empty()) {
            auto [x, y] = queue.front();
            queue.pop();
            
            int dirs[4][2] = {{0,-1}, {1,0}, {0,1}, {-1,0}};
            
            for (auto& d : dirs) {
                int nx = x + d[0];
                int ny = y + d[1];
                
                if (nx >= 0 && nx < W && ny >= 0 && ny < H && !walls[ny][nx]) {
                    int newCost = integration[y][x] + cost[ny][nx];
                    
                    if (newCost < integration[ny][nx]) {
                        integration[ny][nx] = newCost;
                        queue.push({nx, ny});
                    }
                }
            }
        }
        
        // 2. 计算流向场
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (walls[y][x]) continue;
                
                int minCost = integration[y][x];
                int bestX = x, bestY = y;
                
                int dirs[4][2] = {{0,-1}, {1,0}, {0,1}, {-1,0}};
                
                for (auto& d : dirs) {
                    int nx = x + d[0];
                    int ny = y + d[1];
                    
                    if (nx >= 0 && nx < W && ny >= 0 && ny < H) {
                        if (integration[ny][nx] < minCost) {
                            minCost = integration[ny][nx];
                            bestX = nx;
                            bestY = ny;
                        }
                    }
                }
                
                // 流向目标
                flow[y][x] = {bestX - x, bestY - y};
            }
        }
    }
    
    void printCostField() {
        std::cout << BOLD << "代价场 (数字越小离目标越近):\n" << RESET;
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (walls[y][x]) {
                    std::cout << RED << "██" << RESET;
                } else if (integration[y][x] < 10) {
                    std::cout << GREEN << " " << integration[y][x] << RESET;
                } else if (integration[y][x] < 50) {
                    std::cout << YELLOW << std::setw(2) << integration[y][x] << RESET;
                } else if (integration[y][x] < 100) {
                    std::cout << BLUE << std::setw(2) << integration[y][x] << RESET;
                } else {
                    std::cout << " " << (integration[y][x] % 10);
                }
            }
            std::cout << "\n";
        }
    }
    
    void printFlowField() {
        std::cout << BOLD << "流向场 (箭头指向目标):\n" << RESET;
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (walls[y][x]) {
                    std::cout << RED << "██" << RESET;
                } else {
                    auto [fx, fy] = flow[y][x];
                    
                    if (fx == 0 && fy == 0) {
                        std::cout << GREEN << "● " << RESET;  // 目标
                    } else if (fx == 1 && fy == 0) {
                        std::cout << "→ ";
                    } else if (fx == -1 && fy == 0) {
                        std::cout << "← ";
                    } else if (fx == 0 && fy == 1) {
                        std::cout << "↓ ";
                    } else if (fx == 0 && fy == -1) {
                        std::cout << "↑ ";
                    } else {
                        std::cout << YELLOW << "· " << RESET;
                    }
                }
            }
            std::cout << "\n";
        }
    }
    
    void simulateUnits(int numUnits, int goalX, int goalY) {
        std::cout << BOLD << "\n模拟单位移动:\n" << RESET;
        
        // 随机放置单位
        std::vector<std::pair<double,double>> units;
        for (int i = 0; i < numUnits; i++) {
            units.push_back({rand() % W, rand() % H});
        }
        
        // 移动10帧
        for (int frame = 0; frame < 15; frame++) {
            std::cout << "\n帧 " << frame << ":\n";
            
            // 更新位置
            for (auto& [ux, uy] : units) {
                int x = (int)ux;
                int y = (int)uy;
                
                if (x >= 0 && x < W && y >= 0 && y < H) {
                    auto [fx, fy] = flow[y][x];
                    ux += fx * 0.5;
                    uy += fy * 0.5;
                }
            }
            
            // 渲染
            std::vector<std::vector<char>> canvas(H, std::vector<char>(W, ' '));
            
            // 标记目标
            canvas[goalY][goalX] = 'G';
            
            // 标记单位
            for (auto& [ux, uy] : units) {
                int x = (int)ux;
                int y = (int)uy;
                if (x >= 0 && x < W && y >= 0 && y < H) {
                    canvas[y][x] = 'U';
                }
            }
            
            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    if (walls[y][x]) {
                        std::cout << RED << "██" << RESET;
                    } else if (canvas[y][x] == 'G') {
                        std::cout << GREEN << "G " << RESET;
                    } else if (canvas[y][x] == 'U') {
                        std::cout << YELLOW << "U " << RESET;
                    } else {
                        std::cout << "  ";
                    }
                }
                std::cout << "\n";
            }
        }
    }
};

int main() {
    std::cout << "\n🎮 Flow Field 寻路\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    FlowField ff(20, 15);
    
    // 设置障碍物
    for (int i = 0; i < 8; i++) ff.setWall(5, i);
    for (int i = 5; i < 15; i++) ff.setWall(10, i);
    for (int i = 0; i < 6; i++) ff.setWall(15, 14-i);
    
    std::cout << "目标: (18, 7)\n";
    std::cout << "障碍物: ███\n\n";
    
    // 设置目标
    ff.setGoal(18, 7);
    
    // 显示代价场
    ff.printCostField();
    
    std::cout << "\n按 Enter 查看流向场...\n";
    std::cin.get();
    
    // 显示流向场
    ff.printFlowField();
    
    std::cout << "\n按 Enter 模拟单位移动...\n";
    std::cin.get();
    
    // 模拟10个单位
    ff.simulateUnits(10, 18, 7);
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 Flow Field 核心：\n";
    std::cout << "  • 预计算流向场，O(1)查询\n";
    std::cout << "  • 一次计算，所有单位共享\n";
    std::cout << "  • 适合大规模单位寻路\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • RTS游戏（星际、红警）\n";
    std::cout << "  • 塔防游戏敌人路径\n";
    std::cout << "  • MOBA小兵寻路\n";
    std::cout << "  • 群体AI\n";
    std::cout << "  • 避障导航\n";
    
    return 0;
}
