#include "SunFlower.h"
#include "../config/config.h"

SunFlower::SunFlower(int x, int y) : Plant(x, y, PLANT_WIDTH, PLANT_HEIGHT, SUNFLOWER_HEALTH, SUNFLOWER_COST),
sunTimer(0), sunInterval(SUNFLOWER_PRODUCTION_INTERVAL), sunValue(SUN_VALUE)
{
	::loadimage(&m_imgSunFlower, L"../res/SunFlower.png");
	plantType = 2; 
}

void SunFlower::update()
{
	if (sunTimer < sunInterval)
		sunTimer++;

}

void SunFlower::draw()
{
	::putimage(x, y, PLANT_WIDTH, PLANT_HEIGHT, &m_imgSunFlower, 0, 0);

}

bool SunFlower::canProduceSun() const
{
	return sunTimer >= sunInterval;
}

void SunFlower::resetTimer() {
	sunTimer = 0;
}

int SunFlower::getSunValue() const
{
	return sunValue;
}

int SunFlower::getSunInterval() const
{
	return sunInterval;
}

void SunFlower::setSunInterval(int interval)
{
	sunInterval = interval;
}
