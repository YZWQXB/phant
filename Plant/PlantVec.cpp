#include "PlantVec.h"
#include <algorithm>

void PlantVec::addPlant(unique_ptr<Plant> plant)
{
	if (plant && plant->isAlive())
		plants.push_back(move(plant));
}

void PlantVec::removePlant(Plant* plant)
{
	if (!plant) return;

	auto it = std::find_if(plants.begin(), plants.end(),
		[plant](const std::unique_ptr<Plant>& ptr) {
			return ptr.get() == plant;
		});

	if (it != plants.end()) {
		plants.erase(it);
	}
}

void PlantVec::clear() {

	plants.clear();
}
void PlantVec::update() {

	for (auto& plant : plants) {
		if (plant && plant->isAlive()) {
			plant->update();
		}
	}
}
void PlantVec::draw() {


	for (auto& plant : plants) {
		if (plant && plant->isAlive()) {
			plant->draw();
		}
	}
}


vector<Plant*> PlantVec::getPlants() const
{
	vector<Plant*> result;
	for (const auto& plant : plants) {
		if (plant && plant->isAlive()) {
			result.push_back(plant.get());
		}
	}
	return result;
}


vector<Plant*> PlantVec::getPlantsInRow(int row) const
{
	std::vector<Plant*> result;
	for (const auto& plant : plants) {
		if (plant && plant->isAlive() && plant->getRow() == row) {
			result.push_back(plant.get());
		}
	}
	return result;
}


Plant* PlantVec::getPlantAt(int gridRow, int gridCol) const
{
	for (const auto& plant : plants) {
		if (plant && plant->isAlive() &&
			plant->getRow() == gridRow && plant->getCol() == gridCol) {
			return plant.get();
		}
	}
	return nullptr;
}

size_t PlantVec::getPlantCount() const
{
	return plants.size();
}

void  PlantVec::cleanup() {

	size_t beforeSize = plants.size();

	plants.erase(
		remove_if(plants.begin(), plants.end(),
			[](const std::unique_ptr<Plant>& plant) {
				return !plant || !plant->isAlive();
			}),
		plants.end()
	);


}