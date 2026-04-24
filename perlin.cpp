/**
 * 🎮 Perlin Noise - 程序化生成
 * 
 * 经典的程序化噪声算法
 * 处理问题：生成自然的地形、云朵、火焰等效果
 * 
 * 编译: g++ -O2 -o perlin perlin.cpp -lm
 * 运行: ./perlin
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <random>

#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

class PerlinNoise {
private:
    std::vector<int> p;
    
public:
    PerlinNoise(unsigned int seed = 0) {
        p.resize(512);
        
        std::vector<int> perm(256);
        for (int i = 0; i < 256; i++) perm[i] = i;
        
        std::mt19937 gen(seed);
        for (int i = 255; i > 0; i--) {
            std::uniform_int_distribution<> dis(0, i);
            int j = dis(gen);
            std::swap(perm[i], perm[j]);
        }
        
        for (int i = 0; i < 256; i++) {
            p[i] = perm[i];
            p[256 + i] = perm[i];
        }
    }
    
private:
    double fade(double t) const {
        return t * t * t * (t * (t * 6 - 15) + 10);
    }
    
    double lerp(double a, double b, double t) const {
        return a + t * (b - a);
    }
    
    double grad(int hash, double x, double y) const {
        int h = hash & 7;
        double u = h < 4 ? x : y;
        double v = h < 4 ? y : x;
        return ((h & 1) ? -u : u) + ((h & 2) ? -2.0 * v : 2.0 * v);
    }
    
public:
    double noise(double x, double y) const {
        int X = (int)std::floor(x) & 255;
        int Y = (int)std::floor(y) & 255;
        
        x -= std::floor(x);
        y -= std::floor(y);
        
        double u = fade(x);
        double v = fade(y);
        
        int A = p[X] + Y;
        int B = p[X + 1] + Y;
        
        return lerp(
            lerp(grad(p[A], x, y), grad(p[B], x - 1, y), u),
            lerp(grad(p[A + 1], x, y - 1), grad(p[B + 1], x - 1, y - 1), u),
            v
        );
    }
    
    // 多层噪声 (分形)
    double octaveNoise(double x, double y, int octaves, double persistence = 0.5) const {
        double total = 0;
        double frequency = 1;
        double amplitude = 1;
        double maxValue = 0;
        
        for (int i = 0; i < octaves; i++) {
            total += noise(x * frequency, y * frequency) * amplitude;
            maxValue += amplitude;
            amplitude *= persistence;
            frequency *= 2;
        }
        
        return total / maxValue;
    }
};

int main() {
    std::cout << "\n🎮 Perlin Noise - 程序化生成\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    PerlinNoise perlin(42);
    
    // 生成2D噪声图
    std::cout << BOLD << "1. 基础噪声 (单层):\n" << RESET;
    const int W = 60, H = 25;
    
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            double nx = x * 0.1;
            double ny = y * 0.1;
            double n = perlin.noise(nx, ny);
            
            // 映射到字符
            n = (n + 1) / 2;  // 0-1
            char c;
            if (n < 0.3) c = ' ';
            else if (n < 0.5) c = '.';
            else if (n < 0.7) c = '+';
            else if (n < 0.85) c = '#';
            else c = '@';
            
            std::cout << c;
        }
        std::cout << "\n";
    }
    
    std::cout << "\n" << BOLD << "2. 多层噪声 (4层分形):\n" << RESET;
    
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            double nx = x * 0.05;
            double ny = y * 0.05;
            double n = perlin.octaveNoise(nx, ny, 4, 0.5);
            
            n = (n + 1) / 2;
            char c;
            if (n < 0.35) c = '~';      // 水面
            else if (n < 0.45) c = '.'; // 沙滩
            else if (n < 0.65) c = '"'; // 草地
            else if (n < 0.8) c = '^';  // 山丘
            else c = '▲';               // 山峰
            
            std::cout << c;
        }
        std::cout << "\n";
    }
    
    // 地形生成
    std::cout << "\n" << BOLD << "3. 地形高度图:\n" << RESET;
    
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            double nx = x * 0.08;
            double ny = y * 0.08;
            double n = perlin.octaveNoise(nx, ny, 6, 0.6);
            
            n = (n + 1) / 2;
            
            // 地形类型
            const char* color;
            char c;
            
            if (n < 0.3) {
                color = BLUE;
                c = '~';  // 深水
            } else if (n < 0.4) {
                color = BLUE;
                c = '~';  // 浅水
            } else if (n < 0.45) {
                color = YELLOW;
                c = '.';  // 沙滩
            } else if (n < 0.6) {
                color = GREEN;
                c = '"';  // 草地
            } else if (n < 0.75) {
                color = GREEN;
                c = '#';  // 森林
            } else if (n < 0.85) {
                color = YELLOW;
                c = '^';  // 山地
            } else {
                color = RESET;
                c = '▲';  // 雪山
            }
            
            std::cout << color << c << RESET;
        }
        std::cout << "\n";
    }
    
    // 统计
    std::cout << "\n" << BOLD << "噪声统计:\n" << RESET;
    std::cout << "  单层噪声: 平滑但单调\n";
    std::cout << "  4层分形: 更丰富的细节\n";
    std::cout << "  6层分形: 自然的地形\n";
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 Perlin Noise 核心：\n";
    std::cout << "  • 梯度插值产生平滑噪声\n";
    std::cout << "  • 多层叠加增加细节\n";
    std::cout << "  • 可重复（相同种子）\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • 程序化地形生成\n";
    std::cout << "  • 云朵/火焰效果\n";
    std::cout << "  • 水面波动\n";
    std::cout << "  • 木纹/大理石纹理\n";
    std::cout << "  • 洞穴生成\n";
    std::cout << "  • 植被分布\n";
    
    return 0;
}
