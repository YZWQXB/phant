#include "Plant.h"

Plant::Plant(int x, int y, int width, int height, int health, int cost)
	: GameObject(x, y, width, height, health), cost(cost), row(0), col(0), plantType(0)
{
}


int Plant::getCost() const {
	return cost;
}
int Plant::getRow() const {
	return row;
}
int Plant::getCol() const {
	return col;
}
int Plant::getPlantType() const {
	return plantType;
}

void Plant::setGridPosition(int row, int col)
{
	this->row = row;
	this->col = col;
}
