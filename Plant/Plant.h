#pragma once
#include <memory>
#include <iostream>
using namespace std;
#include "../GameObject/GameObject.h"


class Pea;


class Plant : public GameObject {
protected:
    int cost;           
    int row, col;       
    int plantType;     

public:
    Plant(int x, int y, int width, int height, int health, int cost);
    virtual ~Plant() = default;


    virtual void update() override = 0;
    virtual void draw() override = 0;


    
    int getCost() const;
    int getRow() const;
    int getCol() const;
    int getPlantType() const;

   
    void setGridPosition(int row, int col);
};