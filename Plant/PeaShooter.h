#pragma once
#include <iostream>
using namespace std;
#include "easyx.h"
#include <memory>
#include "../Plant/Plant.h"
#include"../Pea/Pea.h"


class Peashooter : public Plant {
private:
    int shootTimer;       
    int shootInterval;    
    IMAGE m_imgPshoot;         
    IMAGE m_pshoot;

public:
    Peashooter(int x, int y);

    
    void update() override;
    void draw() override;

   
    unique_ptr<Pea> shoot();
    bool canShoot() const;
    void resetTimer();

    int getShootInterval() const;
    void setShootInterval(int interval);


};