#pragma once
#include "easyx.h"
#include"../Zombie/Zombie.h"

class NormalZombie : public Zombie {
private:
    IMAGE m_imgZom;       

public:
    NormalZombie(int x, int y);


    void update() override;
    void draw() override;

};