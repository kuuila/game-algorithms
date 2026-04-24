/**
 * 🎮 球面线性插值 (Slerp)
 * 
 * 3D空间中平滑的旋转插值
 * 处理问题：物体平滑旋转、相机平滑跟随
 * 
 * 编译: g++ -O2 -o slerp slerp.cpp -lm
 * 运行: ./slerp
 */

#include <iostream>
#include <cmath>
#include <iomanip>

#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

struct Quaternion {
    double w, x, y, z;
    
    Quaternion(double w_=1, double x_=0, double y_=0, double z_=0)
        : w(w_), x(x_), y(y_), z(z_) {}
    
    double length() const {
        return std::sqrt(w*w + x*x + y*y + z*z);
    }
    
    Quaternion normalize() const {
        double len = length();
        if (len == 0) return Quaternion(1, 0, 0, 0);
        return Quaternion(w/len, x/len, y/len, z/len);
    }
    
    Quaternion operator*(double s) const {
        return Quaternion(w*s, x*s, y*s, z*s);
    }
    
    Quaternion operator+(const Quaternion& other) const {
        return Quaternion(w + other.w, x + other.x, y + other.y, z + other.z);
    }
    
    double dot(const Quaternion& other) const {
        return w*other.w + x*other.x + y*other.y + z*other.z;
    }
    
    // 欧拉角转四元数
    static Quaternion fromEuler(double roll, double pitch, double yaw) {
        double cr = std::cos(roll * 0.5);
        double sr = std::sin(roll * 0.5);
        double cp = std::cos(pitch * 0.5);
        double sp = std::sin(pitch * 0.5);
        double cy = std::cos(yaw * 0.5);
        double sy = std::sin(yaw * 0.5);
        
        return Quaternion(
            cr * cp * cy + sr * sp * sy,
            sr * cp * cy - cr * sp * sy,
            cr * sp * cy + sr * cp * sy,
            cr * cp * sy - sr * sp * cy
        ).normalize();
    }
    
    // 四元数转欧拉角
    void toEuler(double& roll, double& pitch, double& yaw) const {
        double sinr_cosp = 2 * (w * x + y * z);
        double cosr_cosp = 1 - 2 * (x * x + y * y);
        roll = std::atan2(sinr_cosp, cosr_cosp);
        
        double sinp = 2 * (w * y - z * x);
        if (std::abs(sinp) >= 1)
            pitch = std::copysign(M_PI / 2, sinp);
        else
            pitch = std::asin(sinp);
        
        double siny_cosp = 2 * (w * z + x * y);
        double cosy_cosp = 1 - 2 * (y * y + z * z);
        yaw = std::atan2(siny_cosp, cosy_cosp);
    }
};

// 线性插值 (Lerp)
Quaternion lerp(const Quaternion& a, const Quaternion& b, double t) {
    return (a * (1 - t) + b * t).normalize();
}

// 球面线性插值 (Slerp)
Quaternion slerp(const Quaternion& a, const Quaternion& b, double t) {
    Quaternion qa = a.normalize();
    Quaternion qb = b.normalize();
    
    double dot = qa.dot(qb);
    
    // 如果点积为负，反转一个四元数
    if (dot < 0) {
        qb = qb * -1;
        dot = -dot;
    }
    
    // 如果点积接近1，使用线性插值
    const double DOT_THRESHOLD = 0.9995;
    if (dot > DOT_THRESHOLD) {
        return lerp(qa, qb, t);
    }
    
    // 计算夹角
    double theta_0 = std::acos(dot);
    double theta = theta_0 * t;
    
    double sin_theta = std::sin(theta);
    double sin_theta_0 = std::sin(theta_0);
    
    double s0 = std::cos(theta) - dot * sin_theta / sin_theta_0;
    double s1 = sin_theta / sin_theta_0;
    
    return (qa * s0 + qb * s1).normalize();
}

int main() {
    std::cout << "\n🎮 球面线性插值 (Slerp)\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    std::cout << BOLD << "四元数插值 vs 线性插值\n\n" << RESET;
    
    // 起始旋转：0度
    Quaternion start = Quaternion::fromEuler(0, 0, 0);
    
    // 目标旋转：180度 (绕Y轴)
    Quaternion end = Quaternion::fromEuler(0, M_PI, 0);
    
    std::cout << "起始旋转: " << GREEN << "0°" << RESET << "\n";
    std::cout << "目标旋转: " << GREEN << "180°" << RESET << "\n\n";
    
    std::cout << "插值结果:\n";
    std::cout << "────────────────────────────────────────────────────\n";
    std::cout << "  t   |  Lerp    |  Slerp   |  差异\n";
    std::cout << "──────┼──────────┼──────────┼───────\n";
    
    for (int i = 0; i <= 10; i++) {
        double t = i / 10.0;
        
        Quaternion l = lerp(start, end, t);
        Quaternion s = slerp(start, end, t);
        
        double lroll, lpitch, lyaw;
        double sroll, spitch, syaw;
        
        l.toEuler(lroll, lpitch, lyaw);
        s.toEuler(sroll, spitch, syaw);
        
        // 转为度数
        double ldeg = lyaw * 180.0 / M_PI;
        double sdeg = syaw * 180.0 / M_PI;
        
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "  " << (int)(t*100) << "%  |  ";
        
        if (std::abs(ldeg - sdeg) < 5) {
            std::cout << std::setw(6) << ldeg << "°  |  "
                      << std::setw(6) << sdeg << "°  |  "
                      << "相同\n";
        } else {
            std::cout << YELLOW << std::setw(6) << ldeg << "°" << RESET << "  |  "
                      << GREEN << std::setw(6) << sdeg << "°" << RESET << "  |  "
                      << BLUE << std::abs(ldeg - sdeg) << "°" << RESET << "\n";
        }
    }
    
    // 演示大角度旋转
    std::cout << "\n" << BOLD << "大角度旋转演示 (0° → 90° 绕X轴):\n" << RESET;
    
    Quaternion start2 = Quaternion::fromEuler(0, 0, 0);
    Quaternion end2 = Quaternion::fromEuler(M_PI/2, 0, 0);
    
    std::cout << "Slerp 插值动画:\n  [";
    for (int i = 0; i <= 20; i++) {
        double t = i / 20.0;
        Quaternion q = slerp(start2, end2, t);
        
        double roll, pitch, yaw;
        q.toEuler(roll, pitch, yaw);
        
        double deg = roll * 180.0 / M_PI;
        std::cout << std::setw(2) << (int)deg;
        if (i < 20) std::cout << "→";
    }
    std::cout << "]\n";
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 Slerp 核心：\n";
    std::cout << "  • 在球面上沿着最短路径插值\n";
    std::cout << "  • 保持匀速旋转\n";
    std::cout << "  • 避免万向节死锁 (Gimbal Lock)\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • 角色旋转动画\n";
    std::cout << "  • 相机平滑跟随\n";
    std::cout << "  • 物体朝向插值\n";
    std::cout << "  • 骨骼动画\n";
    std::cout << "  • 平滑转身效果\n";
    
    return 0;
}
