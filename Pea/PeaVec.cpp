#include "PeaVec.h"
#include "Pea.h"
#include <iostream>
#include <algorithm>
using namespace std;



void PeaVec::addPea(unique_ptr<Pea> pea)
{
	if (pea && pea->isAlive()) {
		peas.push_back(move(pea));
	}
}

void PeaVec::clear() {
	peas.clear();
}

void PeaVec::update() {
	for (auto& pea : peas) {
		if (pea && pea->isAlive()) {
			pea->update();
		}
	}
}
void PeaVec::draw() {
	for (auto& pea : peas) {
		if (pea && pea->isAlive()) {
			pea->draw();
		}
	}
}
vector<Pea*> PeaVec::getPeas() const
{
	vector<Pea*> result;
	for (const auto& pea : peas) {
		if (pea && pea->isAlive()) {
			result.push_back(pea.get());
		}
	}
	return result;
}

vector<Pea*> PeaVec::getPeasInRow(int row) const
{
	vector<Pea*> result;
	for (const auto& pea : peas) {
		if (pea && pea->isAlive() && pea->getRow() == row) {
			result.push_back(pea.get());
		}
	}
	return result;
}

void PeaVec::checkCollisions(ZombieVec& zombieManager)
{
	for (auto& pea : peas) {
		if (!pea || !pea->isAlive()) continue;

		// 获取豌豆所在行的所有僵尸
		auto zombiesInRow = zombieManager.getZombiesInRow(pea->getRow());

		for (auto* zombie : zombiesInRow) {
			if (zombie && zombie->isAlive() && pea->checkCollision(zombie)) {
				// 豌豆击中僵尸，对僵尸造成伤害
				zombie->takeDamage(pea->getDamage());
				// 标记豌豆为需要移除
				pea->setShouldRemove(true);
				break; // 一个豌豆只能击中一个僵尸
			}
		}
	}
}

void PeaVec::cleanup() {
	auto it = std::remove_if(peas.begin(), peas.end(),
		[](const unique_ptr<Pea>& pea) {
			return !pea || pea->shouldRemove() || !pea->isAlive();
		});
	peas.erase(it, peas.end());
}