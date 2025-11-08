#include "ZombieVec.h"
#include <iostream>
#include <algorithm>

void ZombieVec::addZombie(std::unique_ptr<Zombie> zombie) {
    if (zombie && zombie->isAlive()) {
        zombies.push_back(std::move(zombie));
    }
}

void ZombieVec::removeZombie(Zombie* zombie) {
    auto it = std::find_if(zombies.begin(), zombies.end(),
        [zombie](const std::unique_ptr<Zombie>& ptr) {
            return ptr.get() == zombie;
        });

    if (it != zombies.end()) {
        zombies.erase(it);
    }
}

void ZombieVec::clear() {
    zombies.clear();
}

void ZombieVec::update() {
    for (auto& zombie : zombies) {
        if (zombie && zombie->isAlive()) {
            zombie->update();
        }
    }
}

void ZombieVec::draw() {
    for (auto& zombie : zombies) {
        if (zombie && zombie->isAlive()) {
            zombie->draw();
        }
    }
}

std::vector<Zombie*> ZombieVec::getZombies() const {
    std::vector<Zombie*> result;
    for (const auto& zombie : zombies) {
        result.push_back(zombie.get());
    }
    return result;
}

std::vector<Zombie*> ZombieVec::getZombiesInRow(int row) const {
    std::vector<Zombie*> result;
    for (const auto& zombie : zombies) {
        if (zombie && zombie->isAlive() && zombie->getRow() == row) {
            result.push_back(zombie.get());
        }
    }
    return result;
}

bool ZombieVec::hasZombieAtLeftEdge() const {
    const int leftEdge = 0; // ×ó±ß½çÎ»ÖÃ

    for (const auto& zombie : zombies) {
        if (zombie && zombie->isAlive() && zombie->getX() <= leftEdge) {
            return true;
        }
    }
    return false;
}

void ZombieVec::cleanup() {
 
    zombies.erase(
        std::remove_if(zombies.begin(), zombies.end(),
            [](const std::unique_ptr<Zombie>& zombie) {
                return !zombie || !zombie->isAlive();
            }),
        zombies.end()
    );
}

