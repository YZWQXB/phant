#include "Sun.h"
#include "../config/config.h"

Sun::Sun(int x, int y, int value)
    : GameObject(x, y, SUN_WIDTH, SUN_HEIGHT, 1), value(value), fallSpeed(0.1), isFalling(false), targetY(y), maxTime(400), timer(0), iscollect(true)
{
    ::loadimage(&m_pSun, L"../res/frame_7.Png");
  /*  y = -SUN_HEIGHT - (rand() % 100);   
    targetY = y;
    if (targetY < 50 || targetY > GAME_AREA_HEIGHT - SUN_HEIGHT) {
        targetY = 100 + (rand() % (GAME_AREA_HEIGHT - 200));
    }*/

}

void Sun::update()
{
    if (iscollect) return;
   /* if (y < targetY && isFalling) {
        y += fallSpeed;
        if (y >= targetY) {
            y = targetY;
            isFalling = false;
        }
    }*/
}

void Sun::draw()
{
    ::putimage(x, y,&m_pSun);
}

bool Sun::shouldDisappear() const
{
    if (timer >= maxTime)
        return true;
    return false;
}

void Sun::setTargetY(int targetY)
{
    this->targetY = targetY;
    isFalling = true;
}

void Sun::collect()
{

    timer = maxTime;

}

int Sun::getValue() const
{

    return value;
}
