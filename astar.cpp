/**
 * 🎮 A* 寻路算法
 * 
 * 游戏中最经典的路径规划算法
 * 处理问题：地图上两点之间的最短路径
 * 
 * 编译: g++ -O2 -o astar astar.cpp
 * 运行: ./astar
 */

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>

#define WALL '#'
#define EMPTY '.'
#define PATH '*'
#define START 'S'
#define END 'E'

struct Node {
    int x, y;
    int g;  // 从起点到当前的距离
    int h;  // 当前到终点的估计距离 (启发式)
    int f;  // f = g + h
    Node* parent;
    
    Node(int x_, int y_) : x(x_), y(y_), g(0), h(0), f(0), parent(nullptr) {}
    
    bool operator>(const Node& other) const {
        return f > other.f;
    }
};

class AStar {
public:
    int W, H;
    std::vector<std::vector<char>> grid;
    std::vector<std::vector<bool>> closed;
    std::priority_queue<Node*, std::vector<Node*>, std::greater<Node*>> open;
    
    AStar(int w, int h) : W(w), H(h) {
        grid.resize(H, std::vector<char>(W, EMPTY));
        closed.resize(H, std::vector<bool>(W, false));
    }
    
    void setWall(int x, int y) { grid[y][x] = WALL; }
    void setStart(int x, int y) { grid[y][x] = START; }
    void setEnd(int x, int y) { grid[y][x] = END; }
    
    int heuristic(int x1, int y1, int x2, int y2) {
        // 曼哈顿距离 (4方向移动)
        return abs(x1 - x2) + abs(y1 - y2);
        // 欧几里得距离 (8方向移动)
        // return sqrt(pow(x1-x2, 2) + pow(y1-y2, 2));
    }
    
    std::vector<Node*> getNeighbors(Node* node) {
        std::vector<Node*> neighbors;
        int dx[] = {0, 1, 0, -1};  // 4方向
        int dy[] = {-1, 0, 1, 0};
        
        for (int i = 0; i < 4; i++) {
            int nx = node->x + dx[i];
            int ny = node->y + dy[i];
            
            if (nx >= 0 && nx < W && ny >= 0 && ny < H) {
                if (grid[ny][nx] != WALL) {
                    neighbors.push_back(new Node(nx, ny));
                }
            }
        }
        return neighbors;
    }
    
    std::vector<std::pair<int,int>> findPath(int sx, int sy, int ex, int ey) {
        Node* start = new Node(sx, sy);
        start->h = heuristic(sx, sy, ex, ey);
        start->f = start->g + start->h;
        open.push(start);
        
        while (!open.empty()) {
            Node* current = open.top();
            open.pop();
            
            // 找到终点
            if (current->x == ex && current->y == ey) {
                std::vector<std::pair<int,int>> path;
                Node* node = current;
                while (node) {
                    path.push_back({node->x, node->y});
                    node = node->parent;
                }
                std::reverse(path.begin(), path.end());
                return path;
            }
            
            closed[current->y][current->x] = true;
            
            for (Node* neighbor : getNeighbors(current)) {
                if (closed[neighbor->y][neighbor->x]) continue;
                
                neighbor->g = current->g + 1;
                neighbor->h = heuristic(neighbor->x, neighbor->y, ex, ey);
                neighbor->f = neighbor->g + neighbor->h;
                neighbor->parent = current;
                
                open.push(neighbor);
            }
        }
        
        return {};  // 无路径
    }
    
    void printPath(const std::vector<std::pair<int,int>>& path) {
        auto gridCopy = grid;
        for (size_t i = 1; i < path.size() - 1; i++) {
            int x = path[i].first;
            int y = path[i].second;
            if (gridCopy[y][x] != START && gridCopy[y][x] != END) {
                gridCopy[y][x] = PATH;
            }
        }
        
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                std::cout << gridCopy[y][x] << ' ';
            }
            std::cout << "\n";
        }
    }
};

int main() {
    std::cout << "\n🎮 A* 寻路算法\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    AStar astar(15, 10);
    
    // 设置障碍物 (迷宫)
    int walls[][2] = {
        {3,1},{3,2},{3,3},{3,4},{3,5},
        {6,5},{6,6},{6,7},{6,8},
        {9,1},{9,2},{9,3},
        {11,4},{11,5},{11,6},{11,7},{11,8}
    };
    for (auto& w : walls) astar.setWall(w[0], w[1]);
    
    astar.setStart(1, 1);
    astar.setEnd(13, 8);
    
    std::cout << "地图 (S=起点, E=终点, #=墙):\n";
    astar.printPath({});
    
    std::cout << "\n按 Enter 寻找路径...\n";
    std::cin.get();
    
    auto path = astar.findPath(1, 1, 13, 8);
    
    if (path.empty()) {
        std::cout << "❌ 无路径可达！\n";
    } else {
        std::cout << "✅ 找到路径！步数: " << path.size() - 1 << "\n\n";
        astar.printPath(path);
    }
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 A* 算法核心：\n";
    std::cout << "  • f(n) = g(n) + h(n)\n";
    std::cout << "  • g(n): 起点到n的实际距离\n";
    std::cout << "  • h(n): n到终点的启发式估计\n";
    std::cout << "  • 使用优先队列取最小f值\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • RTS游戏单位寻路\n";
    std::cout << "  • 回合制游戏角色移动\n";
    std::cout << "  • 迷宫求解\n";
    std::cout << "  • NPC 巡逻路径\n";
    
    return 0;
}
