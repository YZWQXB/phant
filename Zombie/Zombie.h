#pragma once
#include <memory>
#include <iostream>
using namespace std;
#include "../GameObject/GameObject.h"
#include "../Plant/Plant.h"
#include <vector>

class Zombie : public GameObject {
public:
    int row;             
    float speed;          
    int damage;          
    int attackTimer;      
    int attackInterval;  
    bool attacking;    

    Plant* targetPlant;  

public:
    Zombie(int x, int y, int width, int height, int health, float speed, int damage);
    virtual ~Zombie() = default;

    virtual void update() override = 0;
    virtual void draw() override = 0;

 
    virtual void move();
    virtual void attack();
    virtual void findTarget(vector<Plant*>& plants);
    float getAttackRange() const;

    virtual void takeDamage(int damage) {
        health -= damage;
        if (health <= 0) {
            health = 0;
            alive = false;
         
        }
    }
  
    int getRow() const;
    float getSpeed() const;
    int getDamage() const;
    bool isAttacking() const;
    Plant* getTarget() const;
    void onTargetDestroyed();

    bool isInAttackRange() const;


    void setSpeed(float newSpeed);
    void setTarget(Plant* plant);
    void setRow(int newRow);
};