/**
 * 🎮 Dijkstra 最短路径
 * 
 * 经典的单源最短路径算法
 * 处理问题：带权图的最短路径（无负权边）
 * 
 * 编译: g++ -O2 -o dijkstra dijkstra.cpp
 * 运行: ./dijkstra
 */

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RED "\033[31m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

struct Edge {
    int to;
    int weight;
    Edge(int t, int w) : to(t), weight(w) {}
};

class Graph {
public:
    int V;
    std::vector<std::vector<Edge>> adj;
    
    Graph(int v) : V(v), adj(v) {}
    
    void addEdge(int from, int to, int weight) {
        adj[from].push_back(Edge(to, weight));
        adj[to].push_back(Edge(from, weight));  // 无向图
    }
    
    // Dijkstra 算法
    std::pair<std::vector<int>, std::vector<int>> dijkstra(int start) {
        std::vector<int> dist(V, std::numeric_limits<int>::max());
        std::vector<int> prev(V, -1);
        
        // 优先队列: {距离, 节点}
        std::priority_queue<std::pair<int,int>, 
                           std::vector<std::pair<int,int>>,
                           std::greater<std::pair<int,int>>> pq;
        
        dist[start] = 0;
        pq.push({0, start});
        
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            
            // 如果当前距离大于已知距离，跳过
            if (d > dist[u]) continue;
            
            for (auto& e : adj[u]) {
                int newDist = dist[u] + e.weight;
                
                if (newDist < dist[e.to]) {
                    dist[e.to] = newDist;
                    prev[e.to] = u;
                    pq.push({newDist, e.to});
                }
            }
        }
        
        return {dist, prev};
    }
    
    // 重建路径
    std::vector<int> getPath(int start, int end, const std::vector<int>& prev) {
        std::vector<int> path;
        
        for (int at = end; at != -1; at = prev[at]) {
            path.push_back(at);
        }
        
        std::reverse(path.begin(), path.end());
        
        if (path[0] != start) {
            return {};  // 无路径
        }
        
        return path;
    }
    
    void print() {
        std::cout << BOLD << "图结构:\n" << RESET;
        for (int i = 0; i < V; i++) {
            std::cout << "  节点" << i << " -> ";
            for (auto& e : adj[i]) {
                std::cout << "(" << e.to << ",w=" << e.weight << ") ";
            }
            std::cout << "\n";
        }
    }
};

int main() {
    std::cout << "\n🎮 Dijkstra 最短路径\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    // 创建游戏地图（节点代表地点，边代表路径）
    Graph g(9);
    
    // 游戏场景：城镇地图
    // 0: 村庄, 1: 森林, 2: 河流, 3: 山脉, 4: 桥
    // 5: 废墟, 6: 洞穴, 7: 城堡, 8: 宝藏
    
    g.addEdge(0, 1, 4);   // 村庄-森林
    g.addEdge(0, 2, 2);   // 村庄-河流
    g.addEdge(1, 3, 5);   // 森林-山脉
    g.addEdge(1, 4, 1);   // 森林-桥
    g.addEdge(2, 4, 3);   // 河流-桥
    g.addEdge(2, 5, 6);   // 河流-废墟
    g.addEdge(3, 6, 2);   // 山脉-洞穴
    g.addEdge(4, 5, 4);   // 桥-废墟
    g.addEdge(4, 7, 3);   // 桥-城堡
    g.addEdge(5, 8, 5);   // 废墟-宝藏
    g.addEdge(6, 8, 1);   // 洞穴-宝藏
    g.addEdge(7, 8, 2);   // 城堡-宝藏
    
    g.print();
    
    // 从村庄(0)到宝藏(8)的最短路径
    std::cout << "\n" << BOLD << "任务: 从村庄(0)到宝藏(8)\n" << RESET;
    
    auto [dist, prev] = g.dijkstra(0);
    
    std::cout << "\n最短距离:\n";
    std::string names[] = {"村庄", "森林", "河流", "山脉", "桥", 
                          "废墟", "洞穴", "城堡", "宝藏"};
    
    for (int i = 0; i < 9; i++) {
        std::cout << "  " << names[i] << "(" << i << "): ";
        if (dist[i] == std::numeric_limits<int>::max()) {
            std::cout << RED << "不可达\n" << RESET;
        } else {
            std::cout << GREEN << dist[i] << RESET << "\n";
        }
    }
    
    // 重建路径
    auto path = g.getPath(0, 8, prev);
    
    std::cout << "\n" << BOLD << "最短路径:\n" << RESET;
    std::cout << GREEN;
    for (size_t i = 0; i < path.size(); i++) {
        std::cout << names[path[i]];
        if (i < path.size() - 1) std::cout << " → ";
    }
    std::cout << RESET << "\n";
    
    std::cout << "总距离: " << YELLOW << dist[8] << RESET << "\n";
    
    // 多个起点
    std::cout << "\n" << BOLD << "多起点最短距离对比:\n" << RESET;
    
    std::vector<int> starts = {0, 1, 2};  // 村庄、森林、河流
    std::string startNames[] = {"村庄", "森林", "河流"};
    
    for (size_t s = 0; s < starts.size(); s++) {
        auto [d, p] = g.dijkstra(starts[s]);
        std::cout << "从" << startNames[s] << "到宝藏: " << d[8] << "\n";
    }
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 Dijkstra 核心：\n";
    std::cout << "  • 贪心策略：每次选最近的未访问节点\n";
    std::cout << "  • 优先队列优化: O((V+E)log V)\n";
    std::cout << "  • 只能处理非负权边\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • RPG游戏地图导航\n";
    std::cout << "  • 策略游戏单位移动\n";
    std::cout << "  • 网络游戏路由\n";
    std::cout << "  • 任务路径规划\n";
    std::cout << "  • 资源采集路线\n";
    
    std::cout << "\n" << BOLD << "与 A* 的区别:\n" << RESET;
    std::cout << "  • Dijkstra: 无启发式，保证最短\n";
    std::cout << "  • A*: 有启发式，更快但不保证最短\n";
    std::cout << "  • Dijkstra 适合：无明确目标时\n";
    std::cout << "  • A* 适合：有明确目标时\n";
    
    return 0;
}
