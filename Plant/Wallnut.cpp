#include "Wallnut.h"
#include "../config/config.h"

Wallnut::Wallnut(int x, int y) : Plant(x, y, PLANT_WIDTH, PLANT_HEIGHT, 100, WALLNUT_COST)
{
	::loadimage(&m_pWallnut, L"../res/WallNut1.png");
	plantType = 3; 
}

void Wallnut::update()
{

}

void Wallnut::draw()
{
	if (alive) {
		::putimage(x, y, PLANT_WIDTH, PLANT_HEIGHT, &m_pWallnut, 0, 0, SRCPAINT);
		::putimage(x, y, PEA_WIDTH, PEA_HEIGHT, &m_pWallnut, 0, 0, SRCAND);

	}
}
