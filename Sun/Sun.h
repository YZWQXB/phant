#pragma once
#include <memory>
#include <iostream>
using namespace std;
#include "../GameObject/GameObject.h"

class Sun : public GameObject {
private:
    int value;           // 阳光值
    int timer;           // 存在时间计时器
    int maxTime;         // 最大存在时间
    int targetY;         // 目标Y坐标（下落动画）
    bool isFalling;      // 是否下落
    float fallSpeed;     // 下落速度
    bool iscollect;      //阳光已被收集
    IMAGE m_pSun;       // 纹理图片

public:
    Sun(int x, int y, int value = 25);


    void update() override;
    void draw() override;

    // 阳光特有方法
    bool shouldDisappear() const;
    void setTargetY(int targetY);
    void collect();  // 被收集

    // Getter方法
    int getValue() const;

    bool getIsFalling() const { return isFalling; }


};