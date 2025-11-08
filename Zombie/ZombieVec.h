#pragma once
#include <iostream>
using namespace std;
#include <vector>
#include "../Zombie/Zombie.h"

class ZombieVec {
private:
    vector<unique_ptr<Zombie>> zombies;

public:
    // 僵尸管理
    void addZombie(unique_ptr<Zombie> zombie);
    void removeZombie(Zombie* zombie);
    void clear();

    // 更新和绘制
    void update();
    void draw();

    // 查询方法
    vector<Zombie*> getZombies() const;
    vector<Zombie*> getZombiesInRow(int row) const;
    bool hasZombieAtLeftEdge() const;  // 检查是否有僵尸到达左边界

    // 清理死亡僵尸
    void cleanup();
};