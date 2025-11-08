#include "Zombie.h"
#include "../config/config.h"
#include <algorithm>

Zombie::Zombie(int x, int y, int width, int height, int health, float speed, int damage)
    : GameObject(x, y, width, height, health),
    row(0),
    speed(ZOMBIE_SPEED),
    damage(40),
    attackTimer(0),
    attackInterval(80),
    attacking(false),
    targetPlant(nullptr)
{
}

void Zombie::move() {

    if (!attacking && targetPlant == nullptr) { 
        x -= speed;
    }
}



void Zombie::findTarget(vector<Plant*>& plants) {
   
    if (attacking || targetPlant != nullptr) {
        return;
    }

    auto it = find_if(plants.begin(), plants.end(), [this](Plant* plant) {
        return plant && plant->isAlive() &&
            plant->getRow() == row &&
            plant->getX() > x &&  
            plant->getX() - x < getAttackRange();
        });

    if (it != plants.end()) {
        targetPlant = *it;
        attacking = true;
        attackTimer = 0;
    }
}

void Zombie::update() {
    if (!alive) return;

    // 检查当前目标是否有效
    if (targetPlant && (!targetPlant->isAlive() || !isInAttackRange())) {
        targetPlant = nullptr;
        attacking = false;
    }

    // 如果有攻击目标，尝试攻击
    if (targetPlant && targetPlant->isAlive()) {
        if (isInAttackRange()) {
            attack();
        }
        else {
            
            move();
        }
    }
    else {
      
        move();
    }
}

void Zombie::attack() {
    // 前置条件检查
    if (!targetPlant || !targetPlant->isAlive() || !isInAttackRange()) {
        attacking = false;
        return;
    }

    attacking = true;
    attackTimer++;

    // 达到攻击间隔时造成伤害
    if (attackTimer >= attackInterval) {
        // 再次检查目标有效性
        if (targetPlant && targetPlant->isAlive()) {
            // 造成伤害
            targetPlant->takeDamage(damage);
            attackTimer = 0; // 重置计时器

            // 检查植物是否死亡
            if (!targetPlant->isAlive()) {
                // 植物死亡，停止攻击
                onTargetDestroyed();
            }
        }
        else {
            // 目标植物已死亡或无效
            onTargetDestroyed();
        }
    }
}

bool Zombie::isInAttackRange() const {
    if (!targetPlant) return false;

    // 计算僵尸和植物的碰撞
    int zombieLeft = getX();
    int zombieRight = getX() + getWidth();
    int plantLeft = targetPlant->getX();
    int plantRight = targetPlant->getX() + targetPlant->getWidth();
    return (zombieLeft <= plantRight && zombieRight >= plantLeft);
}

void Zombie::onTargetDestroyed() {
    attacking = false;
    targetPlant = nullptr;
    attackTimer = 0;

}
// Getter
int Zombie::getRow() const {
    return row;
}

float Zombie::getSpeed() const {
    return speed;
}

int Zombie::getDamage() const {
    return damage;
}

bool Zombie::isAttacking() const {
    return attacking;
}

Plant* Zombie::getTarget() const {
    return targetPlant;
}

// Setter
void Zombie::setSpeed(float newSpeed) {
    speed = newSpeed;
}

void Zombie::setTarget(Plant* plant) {
    targetPlant = plant;
    attacking = (plant != nullptr);
    if (attacking) {
        attackTimer = 0;
    }
}

void Zombie::setRow(int newRow) {
    row = newRow;
}

float Zombie::getAttackRange() const {
    return 50.0f; 
}