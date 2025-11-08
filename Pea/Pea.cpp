#include "Pea.h"
#include "../config/config.h"
#include "../Zombie/Zombie.h"


Pea::Pea(int x, int y, int row, float speed, int damage) : GameObject(x, y, PEA_WIDTH, PEA_HEIGHT, 1),
damage(PEA_DAMAGE), speed(speed), row(row), shouldRemoveFlag(false)
{
	::loadimage(&m_imgPea, L"../res/PeaNormal_0.png");
}
 
void Pea::update()
{
	if (alive) {
		x += speed;
		if (x > GAME_AREA_WIDTH) {
			alive = false;
		}
	}
}

void Pea::draw()
{
	::putimage(x, y, PEA_WIDTH, PEA_HEIGHT, &m_imgPea, 0, 0);

}

bool Pea::checkCollision(Zombie* zombie) const
{
	if (!zombie) {
		return false;
	}
	int peaX = this->getX();
	int peaY = this->getY();
	int zombieX = zombie->getX();
	int zombieY = zombie->getY();

	// ¼òµ¥µÄ¾ØÐÎÅö×²¼ì²â
	if (peaX < zombieX + zombie->getWidth() &&
		peaX + this->getWidth() > zombieX &&
		peaY < zombieY + zombie->getHeight() &&
		peaY + this->getHeight() > zombieY) {
		return true;
	}

	return false; 
}



int Pea::getDamage() const
{
	return PEA_DAMAGE;
}

int Pea::getRow() const {

	return row;
}
float Pea::getSpeed() const
{
	return speed;
}

void Pea::setShouldRemove(bool remove)
{
	shouldRemoveFlag = remove;

}

bool Pea::shouldRemove() const
{
	return shouldRemoveFlag;
}

