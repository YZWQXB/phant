#include "PeaShooter.h"
#include "../config/config.h"

Peashooter::Peashooter(int x, int y) : Plant(x, y, PLANT_WIDTH, PLANT_HEIGHT, 50, PEA_SHOOTER_COST)
{
    ::loadimage(&m_imgPshoot, L"../res/Peashooter1.png");
    shootTimer = 0;
    shootInterval = 60; 
    plantType = 1; 
}



void Peashooter::update()
{
    if (alive) {
        shootTimer++;
    }
}

void Peashooter::draw()
{
    if (alive) {

        ::putimage(x, y, PLANT_WIDTH, PLANT_HEIGHT, &m_imgPshoot, 0, 0);
       
    }
}

unique_ptr<Pea> Peashooter::shoot()
{
    // 创建豌豆，从植物位置向右发射
    int peaX = x + PLANT_WIDTH;
    int peaY = y + PLANT_HEIGHT / 2 - PEA_HEIGHT / 2;

    return make_unique<Pea>(peaX, peaY, row, PEA_SPEED, PEA_DAMAGE);
}

bool Peashooter::canShoot() const
{
    return shootTimer >= shootInterval;
}

void Peashooter::resetTimer()
{
    shootTimer = 0;
}

int Peashooter::getShootInterval() const
{
    return shootInterval;
}

void Peashooter::setShootInterval(int interval)
{
    shootInterval = interval;
}

