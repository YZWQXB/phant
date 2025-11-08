#pragma once
#include <iostream>
using namespace std;
#include <vector>
#include <memory>
#include "../Zombie/ZombieVec.h"



class PeaVec {
private:
    vector<unique_ptr<Pea>> peas;

public:
    // 豌豆管理
    void addPea(unique_ptr<Pea> pea);
    void clear();

    // 更新和绘制
    void update();
    void draw();

    // 查询方法
    vector<Pea*> getPeas() const;
    vector<Pea*> getPeasInRow(int row) const;

    // 碰撞检测
    void checkCollisions(ZombieVec& zombieManager);

    // 清理死亡豌豆
    void cleanup();
};