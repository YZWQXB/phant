#pragma once
#include <memory>
#include <iostream>
using namespace std;
#include "../Zombie/Zombie.h"
#include "../GameObject/GameObject.h"


class Pea : public GameObject {
private:
    int damage;           
    float speed;          
    int row;             
    IMAGE m_imgPea;       
    bool shouldRemoveFlag;

public:
    Pea(int x, int y, int row, float speed, int damage = 20);


    void update() override;
    void draw() override;


    bool checkCollision(Zombie* zombie) const;

    // Getter
    int getDamage() const;
    int getRow() const;
    float getSpeed() const;

public:
    void setShouldRemove(bool remove);
    bool shouldRemove() const;
};