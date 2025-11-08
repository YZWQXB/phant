#include "SunVec.h"
#include <iostream>
#include <algorithm>
using namespace std;

void SunVec::addSun(unique_ptr<Sun> sun)
{
    if (sun && sun->isAlive()) {
        suns.push_back(move(sun));
    }
}

void SunVec::update() {
    for (auto& sun : suns) {
        if (sun && sun->isAlive()) {
            sun->update();
        }
    }
}

void SunVec::draw() {
    for (auto& sun : suns) {
        if (sun && sun->isAlive()) {
            sun->draw();
        }
    }
}

Sun* SunVec::getSunAt(int x, int y) const
{
    for (const auto& sun : suns) {
        if (sun && sun->isAlive() && !sun->getIsFalling()) {
            int sunX = sun->getX();
            int sunY = sun->getY();
            int sunWidth = sun->getWidth();
            int sunHeight = sun->getHeight();
            if (x >= sunX && x <= sunX + sunWidth &&
                y >= sunY && y <= sunY + sunHeight) {
                return sun.get();
            }
        }
    }
    return nullptr;
}

vector<Sun*> SunVec::getSuns() const
{
    vector<Sun*> result;
    for (const auto& sun : suns) {
        if (sun && sun->isAlive()) {
            result.push_back(sun.get());
        }
    }
    return result;
}

int SunVec::collectSunAt(int x, int y)
{
    Sun* sun = getSunAt(x, y);
    if (sun) {
        int value = sun->getValue();
        sun->collect();
        return value;
    }
    return 0;
}

void SunVec::cleanup()
{
    auto it = remove_if(suns.begin(), suns.end(),
        [](const unique_ptr<Sun>& sun) {
            return !sun || sun->shouldDisappear() || !sun->isAlive();
        });
    suns.erase(it, suns.end());
}
