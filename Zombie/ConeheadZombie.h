#pragma once
#include "easyx.h"
#include"../Zombie/Zombie.h"

class ConeheadZombie : public Zombie {
private:
    int coneHealth;       
    int maxConeHealth;   
    IMAGE m_imgCzom;        

public:
    ConeheadZombie(int x, int y);


    void update() override;
    void draw() override;


};