#pragma once
#include "easyx.h"

class GameObject {
protected:
    int x, y;
    int width, height;
    int health;
    int maxHealth;
    bool alive;

public:
    GameObject(int x, int y, int width, int height, int health);
    virtual ~GameObject() = default;

    virtual void update() = 0;
    virtual void draw() = 0;


    bool isAlive() const;
    void takeDamage(int damage);
    bool contains(int px, int py) const;


    int getX() const;
    int getY() const;
    int getWidth() const;
    int getHeight() const;
    int getHealth() const;
    int getMaxHealth() const;

    void setPosition(int x, int y);

};