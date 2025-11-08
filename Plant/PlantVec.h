#include <iostream>
using namespace std;
#include <vector>
#include <memory>
#include "../Plant/Plant.h"


class PlantVec {
private:
    vector<unique_ptr<Plant>> plants;

public:
    // 植物管理
    void addPlant(unique_ptr<Plant> plant);
    void removePlant(Plant* plant);
    void clear();

    // 更新和绘制
    void update();
    void draw();

    // 查询方法
    vector<Plant*> getPlants() const;
    vector<Plant*> getPlantsInRow(int row) const;
    Plant* getPlantAt(int gridRow, int gridCol) const;
    size_t getPlantCount() const;

    // 清理死亡植物
    void cleanup();
};