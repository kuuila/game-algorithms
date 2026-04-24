/**
 * 🎮 状态机 (State Machine)
 * 
 * 游戏AI最常用的行为控制
 * 处理问题：管理实体的多种状态和行为切换
 * 
 * 编译: g++ -O2 -o statemachine statemachine.cpp
 * 运行: ./statemachine
 */

#include <iostream>
#include <string>
#include <map>
#include <functional>
#include <vector>
#include <cmath>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

enum class State {
    IDLE,
    PATROL,
    CHASE,
    ATTACK,
    RETREAT,
    DEAD
};

class StateMachine;

class StateHandler {
public:
    virtual ~StateHandler() {}
    virtual void enter(StateMachine* sm) {}
    virtual void update(StateMachine* sm) {}
    virtual void exit(StateMachine* sm) {}
};

class StateMachine {
public:
    State currentState;
    State previousState;
    std::map<State, StateHandler*> handlers;
    int tick = 0;
    
public:
    // 实体属性
    double health = 100;
    double x = 0, y = 0;
    double targetX = 0, targetY = 0;
    double enemyX = -100, enemyY = -100;
    
    StateMachine() : currentState(State::IDLE), previousState(State::IDLE) {}
    
    void setHandler(State state, StateHandler* handler) {
        handlers[state] = handler;
    }
    
    void changeState(State newState) {
        if (currentState == newState) return;
        
        // 退出旧状态
        if (handlers[currentState]) {
            handlers[currentState]->exit(this);
        }
        
        previousState = currentState;
        currentState = newState;
        
        // 进入新状态
        if (handlers[currentState]) {
            handlers[currentState]->enter(this);
        }
        
        std::cout << BLUE << "  → 切换: " << stateName(previousState) 
                  << " → " << stateName(currentState) << RESET << "\n";
    }
    
    void update() {
        tick++;
        
        // 状态转换逻辑
        if (health <= 0) {
            changeState(State::DEAD);
        } else if (enemyX > 0 && enemyX < 50 && enemyY > -20 && enemyY < 20) {
            // 敌人在视野内
            if (health < 30) {
                changeState(State::RETREAT);
            } else if (health > 60 && distance(enemyX, enemyY) < 10) {
                changeState(State::ATTACK);
            } else {
                changeState(State::CHASE);
            }
        } else if (tick % 100 == 0) {
            // 定时巡逻
            changeState(State::PATROL);
        } else if (currentState == State::IDLE && tick % 50 == 0) {
            changeState(State::PATROL);
        }
        
        // 执行当前状态
        if (handlers[currentState]) {
            handlers[currentState]->update(this);
        }
    }
    
    double distance(double tx, double ty) {
        return std::sqrt((x - tx) * (x - tx) + (y - ty) * (y - ty));
    }
    
    std::string getStateName() { return stateName(currentState); }
    
    static std::string stateName(State s) {
        switch (s) {
            case State::IDLE: return "空闲";
            case State::PATROL: return "巡逻";
            case State::CHASE: return "追击";
            case State::ATTACK: return "攻击";
            case State::RETREAT: return "撤退";
            case State::DEAD: return "死亡";
            default: return "未知";
        }
    }
};

// 空闲状态
class IdleState : public StateHandler {
public:
    void enter(StateMachine* sm) override {
        std::cout << GREEN << "  [空闲] 休息中...\n" << RESET;
    }
    void update(StateMachine* sm) override {
        // 恢复生命
        sm->health = std::min(100.0, sm->health + 0.1);
    }
};

// 巡逻状态
class PatrolState : public StateHandler {
public:
    void enter(StateMachine* sm) override {
        std::cout << YELLOW << "  [巡逻] 开始巡逻\n" << RESET;
    }
    void update(StateMachine* sm) override {
        sm->targetX += 5;
        if (sm->targetX > 100) sm->targetX = 0;
        sm->x = sm->targetX;
    }
};

// 追击状态
class ChaseState : public StateHandler {
public:
    void enter(StateMachine* sm) override {
        std::cout << RED << "  [追击] 发现敌人！追击！\n" << RESET;
    }
    void update(StateMachine* sm) override {
        double dx = sm->enemyX - sm->x;
        double dy = sm->enemyY - sm->y;
        double dist = std::sqrt(dx*dx + dy*dy);
        
        if (dist > 0.1) {
            sm->x += (dx / dist) * 3;
        }
    }
};

// 攻击状态
class AttackState : public StateHandler {
public:
    void enter(StateMachine* sm) override {
        std::cout << RED << "  [攻击] 开火！\n" << RESET;
    }
    void update(StateMachine* sm) override {
        // 造成伤害
        sm->health -= 2;
        std::cout << RED << "    → 攻击！敌人血量: " << sm->health << RESET << "\n";
    }
};

// 撤退状态
class RetreatState : public StateHandler {
public:
    void enter(StateMachine* sm) override {
        std::cout << YELLOW << "  [撤退] 血量过低，战略性撤退！\n" << RESET;
    }
    void update(StateMachine* sm) override {
        sm->x -= 2;
        if (sm->x < 0) sm->x = 0;
    }
};

// 死亡状态
class DeadState : public StateHandler {
public:
    void enter(StateMachine* sm) override {
        std::cout << RED << "  [死亡] 💀 已阵亡\n" << RESET;
    }
};

int main() {
    std::cout << "\n🎮 状态机 (State Machine)\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    StateMachine enemy;
    
    // 注册状态处理器
    enemy.setHandler(State::IDLE, new IdleState());
    enemy.setHandler(State::PATROL, new PatrolState());
    enemy.setHandler(State::CHASE, new ChaseState());
    enemy.setHandler(State::ATTACK, new AttackState());
    enemy.setHandler(State::RETREAT, new RetreatState());
    enemy.setHandler(State::DEAD, new DeadState());
    
    std::cout << BOLD << "模拟游戏AI行为:\n\n" << RESET;
    
    // 场景1: 正常巡逻
    std::cout << "────────────────────────────────────────────────────\n";
    std::cout << "场景1: 正常巡逻\n";
    std::cout << "────────────────────────────────────────────────────\n";
    for (int i = 0; i < 10; i++) {
        enemy.update();
    }
    
    // 场景2: 发现敌人
    std::cout << "\n────────────────────────────────────────────────────\n";
    std::cout << "场景2: 发现敌人 (敌人出现在位置 30, 0)\n";
    std::cout << "────────────────────────────────────────────────────\n";
    enemy.enemyX = 30;
    for (int i = 0; i < 5; i++) {
        enemy.update();
    }
    
    // 场景3: 血量过低
    std::cout << "\n────────────────────────────────────────────────────\n";
    std::cout << "场景3: 血量过低，触发撤退\n";
    std::cout << "────────────────────────────────────────────────────\n";
    enemy.health = 25;
    for (int i = 0; i < 5; i++) {
        enemy.update();
    }
    
    // 场景4: 战死
    std::cout << "\n────────────────────────────────────────────────────\n";
    std::cout << "场景4: 血量耗尽\n";
    std::cout << "────────────────────────────────────────────────────\n";
    enemy.health = 100;
    enemy.enemyX = 10;
    enemy.currentState = State::CHASE;  // 强制进入追击
    for (int i = 0; i < 60; i++) {
        enemy.update();
    }
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    std::cout << "💡 状态机核心：\n";
    std::cout << "  • 每个状态独立处理\n";
    std::cout << "  • 状态间清晰转换\n";
    std::cout << "  • 易于扩展新状态\n\n";
    std::cout << "🎯 游戏应用：\n";
    std::cout << "  • 敌人AI\n";
    std::cout << "  • 玩家状态（站立、跑、跳、攻击）\n";
    std::cout << "  • 游戏流程（菜单、暂停、游戏中）\n";
    std::cout << "  • UI状态管理\n";
    std::cout << "  • NPC行为\n";
    
    return 0;
}
