#include "ConeheadZombie.h"
#include "../config/config.h"

 ConeheadZombie::ConeheadZombie(int x, int y) :Zombie(x, y, CZOMBIE_WIDTH, CZOMBIE_HEIGHT, CZOMBIE_HEALTH, CZOMBIE_SPEED, 15),
coneHealth(100), maxConeHealth(100)
{
    ::loadimage(&m_imgCzom, L"../res/ConeheadZombie.png");
}

void ConeheadZombie::update()
{

    if (!isAttacking()) {
        move();
    }
    else {
        attack();
    }
}

void ConeheadZombie::draw()
{
    ::putimage(x, y,&m_imgCzom);
   
}



