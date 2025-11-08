#pragma once
#include <iostream>
using namespace std;
#include "easyx.h"

#include "../Plant/Plant.h"

class SunFlower : public Plant {
private:
    int sunTimer;         
    int sunInterval;     
    int sunValue;         
    IMAGE m_imgSunFlower;       
    IMAGE m_psunflower;

public:
    SunFlower(int x, int y);


    void update() override;
    void draw() override;

    bool canProduceSun() const;
    void resetTimer();
    int getSunValue() const;

   
    int getSunInterval() const;
    void setSunInterval(int interval);


};