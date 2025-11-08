#pragma once
#include <iostream>
using namespace std;
#include "easyx.h"
#include "../Plant/Plant.h"

class Wallnut : public Plant {
private:
    IMAGE m_pWallnut;        // ����ͼƬ
    IMAGE m_pwallnut;

public:
    Wallnut(int x, int y);

    void update() override;
    void draw() override;
};