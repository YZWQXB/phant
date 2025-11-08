#include "NornalZombie.h"
#include "../config/config.h"

NormalZombie::NormalZombie(int x, int y) :Zombie(x, y, ZOMBIE_WIDTH, ZOMBIE_HEIGHT, ZOMBIE_HEALTH, ZOMBIE_SPEED, 10)
{
    ::loadimage(&m_imgZom, L"../res/Zombie.png");
}

void NormalZombie::update()
{
    if (!isAttacking()) {
        move();
    }
    else {
        attack();
    }
}

void NormalZombie::draw()
{
    ::putimage(x, y, &m_imgZom);
   

}


