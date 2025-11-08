#include "GameObject.h"

GameObject::GameObject(int x, int y, int width, int height, int health)
	: x(x), y(y), width(width), height(height), health(health), maxHealth(health), alive(true)
{
}

bool GameObject::isAlive() const
{
	return health > 0 && alive;
}

void GameObject::takeDamage(int damage)
{
	health -= damage;
	if (health <= 0) {
		health = 0;
		alive = false;
	}
}

bool GameObject::contains(int px, int py) const
{
	return  px >= x && px < x + width && py >= y && py < y + height;
}

int GameObject::getX() const
{
	return x;
}

int GameObject::getY() const
{
	return y;
}

int GameObject::getWidth() const
{
	return width;
}

int GameObject::getHeight() const
{
	return height;
}

int GameObject::getHealth() const
{
	return health;
}

int GameObject::getMaxHealth() const
{
	return maxHealth;
}


void GameObject::setPosition(int newX, int newY)
{
	x = newX;
	y = newY;
}
