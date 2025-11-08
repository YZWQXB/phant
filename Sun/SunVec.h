#pragma once
#include <iostream>
using namespace std;
#include <vector>
#include <memory>
#include "Sun.h"

class SunVec {
private:
    vector<unique_ptr<Sun>> suns;

public:
    // 阳光管理
    void addSun(unique_ptr<Sun> sun);
    void clear();

    // 更新和绘制
    void update();
    void draw();

    // 查询方法
    Sun* getSunAt(int x, int y) const;  // 获取指定位置的阳光
    vector<Sun*> getSuns() const;

    // 收集阳光
    int collectSunAt(int x, int y);

    // 清理消失的阳光
    void cleanup();
};