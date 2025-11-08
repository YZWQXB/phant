#pragma once
#include "../CGameFrame/CGameFrame.h"
#include "../CBack/CBack.h"
#include "../Plant/PlantVec.h"
#include "../Zombie/ZombieVec.h"
#include "../Pea/PeaVec.h"
#include "../Sun/SunVec.h"
#include "../config/config.h"


class Game : public CGameFrame {
public:
    CBack m_back;
  
    PlantVec plants;
    ZombieVec zombies;
    PeaVec peas;
    SunVec suns;


    int startX;
    int startY;

private:

    int sunlight;
    int zombiesKilled;
    int zombiesToWin;
    int gameState;
    int selectedPlantType;
    int zombieSpawnTimer;
    int sunSpawnTimer;



    Plant* plantGrid[GRID_ROWS][GRID_COLS];

public:
    Game();
    virtual ~Game();


    void On_WM_TIMER(WPARAM, LPARAM);
    void On_WM_KEYDOWN(int key);
    void On_WM_LBUTTONDOWN(int x, int y);
    void On_WM_RBUTTONDOWN(int x, int y);
    void InitMsgMap();


    void On_Init();
    void On_Paint();
    void On_Close();
    void update();
    void draw();
    void SetTimer();
    void KillTimer();


    void spawnZombie();
    void spawnSun();
    void checkCollisions();
    void cleanup();
    void handlePeaShooting();
    void handleSunProduction();
    bool hasZombieInRow(int row);



    bool canPlacePlant(int row, int col);
    void placePlant(int row, int col, int plantType);
    void selectPlantType(int type);


    void addSunlight(int amount) { sunlight += amount; }
    bool spendSunlight(int amount);


    bool isGameOver() const;
    void checkWinCondition();


    void screenToGrid(int screenX, int screenY, int& gridRow, int& gridCol);
    void gridToScreen(int gridRow, int gridCol, int& screenX, int& screenY);


    void drawUI();
    void drawGameStatus();
};