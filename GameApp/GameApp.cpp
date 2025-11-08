#include "GameApp.h"
#include"../config/config.h"
#include <random>
#include <ctime>
#include <algorithm>
#include "../Plant/PeaShooter.h"
#include "../Plant/SunFlower.h"
#include "../Plant/Wallnut.h"
#include "../Zombie/NornalZombie.h"
#include "../Zombie/ConeheadZombie.h"
#include "../Sun/Sun.h"
#include "../CBack/CBack.h"

WND_PARAM(1200 + 16, 600 + 39, 500, 100, L"植物大战僵尸")
CREATE_OBJECT(Game)


Game::Game() : sunlight(50), zombiesKilled(0), zombiesToWin(GAME_WIN_DATA), gameState(GAME_RUNNING),
selectedPlantType(0), zombieSpawnTimer(0), sunSpawnTimer(0) ,  startX(0)
, startY(0)
                   
{
	// 初始化随机数种子
	srand(static_cast<unsigned int>(time(nullptr)));

	// 初始化植物网格
	for (int i = 0; i < GRID_ROWS; i++) {
		for (int j = 0; j < GRID_COLS; j++) {
			plantGrid[i][j] = nullptr;
		}
	}
}

Game::~Game()
{

}

void Game::On_WM_TIMER(WPARAM w, LPARAM)
{
	switch (w) {

	case GAME_UPDATE_TIMER:
		if (gameState == GAME_RUNNING) update();
		break;
	case ZOMBIE_SPAWN_TIMER:
		if (gameState == GAME_RUNNING) spawnZombie();
		break;
	case SUN_SPAWN_TIMER:
		if (gameState == GAME_RUNNING) spawnSun();
		break;
	case PEA_MOVE_TIME:
		if (gameState == GAME_RUNNING) {
			peas.update(); 
		}
		break;
	}
}

void Game::On_WM_KEYDOWN(int key)
{
	switch (key) {
	case '1':
		selectPlantType(1);
		break;
	case '2':
		selectPlantType(2);
		break;
	case '3':
		selectPlantType(3);
		break;
	case 'P':
	case 'p':
		if (gameState == GAME_RUNNING) {
			gameState = GAME_PAUSED;			
		}
		else if (gameState == GAME_PAUSED) gameState = GAME_RUNNING;
		break;
	case 'Q':
	case 'q':
		PostQuitMessage(0);
		break;
	}
}

void Game::On_WM_LBUTTONDOWN(int x, int y)
{
	if (gameState != GAME_RUNNING) return;


	Sun* clickedSun = suns.getSunAt(x, y);
	if (clickedSun) {
		addSunlight(clickedSun->getValue());
		clickedSun->takeDamage(1);
		return;
	}


	if (x >= GAME_AREA_WIDTH && x < WINDOW_WIDTH) {
		if (y >= 50 && y < 150) selectPlantType(1);
		else if (y >= 150 && y < 250) selectPlantType(2);
		else if (y >= 250 && y < 350) selectPlantType(3);
		return;
	}


	if (x >= 0 && x < GAME_AREA_WIDTH && y >= 0 && y < GAME_AREA_HEIGHT) {
		int gridRow, gridCol;
		screenToGrid(x, y, gridRow, gridCol);
		if (canPlacePlant(gridRow, gridCol)) {
			placePlant(gridRow, gridCol, selectedPlantType);
		}
	}
}

void Game::On_WM_RBUTTONDOWN(int x, int y)
{
	selectedPlantType = 0;
}

void Game::InitMsgMap()
{
		INIT_MSGMAP(WM_CLOSE, EX_WINDOW, Game)
		INIT_MSGMAP(WM_PAINT, EX_WINDOW, Game)
		INIT_MSGMAP(WM_TIMER, EX_WINDOW, Game)
		INIT_MSGMAP(WM_KEYDOWN, EX_KEY, Game)
		INIT_MSGMAP(WM_LBUTTONDOWN, EX_MOUSE, Game)
		INIT_MSGMAP(WM_RBUTTONDOWN, EX_MOUSE, Game)
}

void Game::On_Init()
{
	
	m_back.init();

	// 设置定时器
	SetTimer();

	// 初始化游戏状态
	gameState = GAME_RUNNING;
	sunlight = 50;
	zombiesKilled = 0;
	selectedPlantType = 0;

}

void Game::On_Paint()
{
	if (gameState == GAME_RUNNING) {
		draw();
	}
}

void Game::update() {
	// 更新所有游戏对象
	plants.update();
	zombies.update();
	peas.update();
	suns.update();

	// 处理豌豆射手发射豌豆
	handlePeaShooting();

	// 处理向日葵产生阳光
	handleSunProduction();

	// 检查碰撞
	checkCollisions();

	// 清理死亡的对象
	plants.cleanup();
	zombies.cleanup();
	peas.cleanup();
	suns.cleanup();

	// 检查游戏结束条件
	if (isGameOver()) {
		gameState = GAME_OVER;	
		::MessageBox(m_hwnd, L"游戏结束", L"提示", MB_OK);
		::PostMessage(m_hwnd, WM_CLOSE, 0, 0); 
	}

	
	// 检查胜利条件
	checkWinCondition();
}


void Game::draw() {
	// 清屏
	cleardevice();

	// 绘制背景
	m_back.draw();

	// 绘制所有游戏对象
	plants.draw();
	zombies.draw();
	peas.draw();
	suns.draw();

	// 绘制UI
	drawUI();
	drawGameStatus();


}
void Game::On_Close()
{
	// 清理定时器
	KillTimer();

	plants.cleanup();
	zombies.cleanup();
	peas.cleanup();
	suns.cleanup();
}


void Game::SetTimer()
{
	::SetTimer(m_hwnd, GAME_UPDATE_TIMER, 50, nullptr);
	::SetTimer(m_hwnd, ZOMBIE_SPAWN_TIMER, 7000, nullptr);
	::SetTimer(m_hwnd, SUN_SPAWN_TIMER, SUN_SPAWN_INTERVAL, nullptr);
	::SetTimer(m_hwnd, PEA_MOVE_TIME, PEA_INTERVAL, nullptr);

}

void Game::KillTimer()
{
	::KillTimer(m_hwnd, GAME_UPDATE_TIMER);
	::KillTimer(m_hwnd, ZOMBIE_SPAWN_TIMER);
	::KillTimer(m_hwnd, SUN_SPAWN_TIMER);
	::KillTimer(m_hwnd, PEA_MOVE_TIME);
}

void Game::spawnZombie()
{

	int zombieType = rand() % 100;

	int row = rand() % GRID_ROWS;

	int screenX, screenY;
	gridToScreen(row, GRID_COLS, screenX, screenY);
	screenX = WINDOW_WIDTH;

	unique_ptr<Zombie> zombie;

	if (zombieType < 60) { 
		zombie = make_unique<NormalZombie>(screenX, screenY);
	}
	else {  
		zombie = make_unique<ConeheadZombie>(screenX, screenY);
	}

	zombie->setRow(row);
	zombies.addZombie(move(zombie));
}

void Game::spawnSun()
{
	/*int targetX = GRID_OFFSET_X + (rand() % (GRID_COLS * GRID_WIDTH - SUN_WIDTH));
	int targetY = 100 + (rand() % (GAME_AREA_HEIGHT - 200));


	auto sun = make_unique<Sun>(targetX, targetY, SUN_VALUE);*/
	int sunX = rand() % (GAME_AREA_WIDTH - SUN_WIDTH);
	int sunY = rand() % (GAME_AREA_HEIGHT - SUN_HEIGHT);

	auto sun = make_unique<Sun>(sunX, sunY, SUN_VALUE);
	suns.addSun(move(sun));
}

void Game::checkCollisions()
{
	auto zombieList = zombies.getZombies();
	auto peaList = peas.getPeas();

	for (auto& pea : peaList) {
		if (!pea || !pea->isAlive()) continue;

		for (auto& zombie : zombieList) {
			if (!zombie || !zombie->isAlive()) continue;

			// 改进的碰撞检测
			if (pea->getRow() == zombie->getRow()) {
				int peaRight = pea->getX() + PEA_WIDTH;
				int zombieLeft = zombie->getX();

				// 当豌豆接触到僵尸时
				if (peaRight >= zombieLeft && pea->getX() <= zombieLeft) {
					// 僵尸受到伤害
					zombie->takeDamage(pea->getDamage());
					pea->takeDamage(1); // 豌豆消失

					// 如果僵尸死亡，增加击杀计数
					if (!zombie->isAlive()) {
						zombiesKilled++;
					}
					break;
				}
			}
		}
	}

	// 检查僵尸和植物的碰撞
	auto plantList = plants.getPlants();
	for (auto& zombie : zombieList) {
		if (zombie && zombie->isAlive()) {

			vector<Plant*> plantPtrs;
			for (auto& plant : plantList) {
				if (plant && plant->isAlive()) {
					plantPtrs.push_back(move(plant));
				}
			}

			zombie->findTarget(plantPtrs);
		}
	}
}

void Game::handlePeaShooting()
{
	auto plantList = plants.getPlants();
	for (auto& plant : plantList) {
		if (!plant || !plant->isAlive()) continue;

		if (plant->getPlantType() == 1) {
			Peashooter* peaShooter = dynamic_cast<Peashooter*>(plant);
			if (peaShooter && peaShooter->canShoot()) {

				// 检查该行是否有僵尸
				int plantRow = plant->getRow();
				if (hasZombieInRow(plantRow)) {
					auto pea = peaShooter->shoot();
					if (pea) {
						peas.addPea(move(pea));
						peaShooter->resetTimer();
					}
				}
			}
		}
	}
}

bool Game::hasZombieInRow(int row)
{
	auto zombieList = zombies.getZombies();
	for (auto& zombie : zombieList) {
		if (zombie && zombie->isAlive() && zombie->getRow() == row) {
			return true;
		}
	}
	return false;
}

void Game::handleSunProduction()
{
	auto plantList = plants.getPlants();
	for (auto& plant : plantList) {
		if (!plant || !plant->isAlive()) continue;

		// 检查是否是向日葵
		if (plant->getPlantType() == 2) {
			SunFlower* sunFlower = dynamic_cast<SunFlower*>(plant);
			if (sunFlower && sunFlower->canProduceSun()) {
				// 产生阳光
				int sunX = plant->getX() + PLANT_WIDTH / 2 - SUN_WIDTH / 2;
				int sunY = plant->getY() + PLANT_HEIGHT;
				auto sun = make_unique<Sun>(sunX, sunY, sunFlower->getSunValue());
				suns.addSun(move(sun));
				sunFlower->resetTimer();
			}
		}
	}
}

bool Game::canPlacePlant(int row, int col)
{
	// 1. 检查网格坐标是否有效
	if (row < 0 || row >= GRID_ROWS || col < 0 || col >= GRID_COLS) {
		return false;
	}

	// 2. 检查该位置是否已有植物
	if (plantGrid[row][col] != nullptr) {
		return false;
	}

	// 3. 检查是否有足够的阳光
	int requiredSunlight = 0;
	switch (selectedPlantType) {
	case 1: // 豌豆射手
		requiredSunlight = PEA_SHOOTER_COST;
		break;
	case 2: // 向日葵
		requiredSunlight = SUNFLOWER_COST;
		break;
	case 3: // 坚果墙
		requiredSunlight = WALLNUT_COST;
		break;
	default:
		return false; 
	}

	if (sunlight < requiredSunlight) {
		return false;
	}
	if (gameState != GAME_RUNNING) {
		return false;
	}
	return true;
}


void Game::placePlant(int row, int col, int plantType)
{
	// 消耗阳光
	switch (plantType) {
	case 1: // 豌豆射手
		spendSunlight(PEA_SHOOTER_COST);
		break;
	case 2: // 向日葵
		spendSunlight(SUNFLOWER_COST);
		break;
	case 3: // 坚果墙
		spendSunlight(WALLNUT_COST);
		break;
	default:
		return;
	}

	// 计算屏幕坐标
	int screenX, screenY;
	gridToScreen(row, col, screenX, screenY);

	unique_ptr<Plant> plant;

	switch (plantType) {
	case 1: // 豌豆射手
		plant = make_unique<Peashooter>(screenX, screenY);
		break;
	case 2: // 向日葵
		plant = make_unique<SunFlower>(screenX, screenY);
		break;
	case 3: // 坚果墙
		plant = make_unique<Wallnut>(screenX, screenY);
		break;
	default:
		return;
	}

	// 设置植物的网格位置
	plant->setGridPosition(row, col);

	// 添加到植物容器
	plants.addPlant(move(plant));

	// 更新网格 - 通过getPlantAt方法获取刚添加的植物
	plantGrid[row][col] = plants.getPlantAt(row, col);
}

void Game::selectPlantType(int type)
{
	selectedPlantType = type;
}

bool Game::spendSunlight(int amount)
{
	if (sunlight >= amount) {
		sunlight -= amount;
		return true;
	}
	return false;
}

bool Game::isGameOver() const
{
	return zombies.hasZombieAtLeftEdge();
}

void Game::checkWinCondition()
{
	if (zombiesKilled >= zombiesToWin) {
		gameState = GAME_WIN;
		::MessageBox(m_hwnd, L"游戏胜利！！！", L"提示", MB_OK);
		::PostMessage(m_hwnd, WM_CLOSE, 0, 0);
	}

}

void Game::screenToGrid(int screenX, int screenY, int& gridRow, int& gridCol)
{
	int adjustedX = screenX - GRID_OFFSET_X;//偏移量避开房子
	int adjustedY = screenY - GRID_OFFSET_Y;

	gridCol = adjustedX / GRID_WIDTH;
	gridRow = adjustedY / GRID_HEIGHT;

	// 确保在有效范围内
	if (gridRow < 0) gridRow = 0;
	if (gridRow >= GRID_ROWS) gridRow = GRID_ROWS - 1;
	if (gridCol < 0) gridCol = 0;
	if (gridCol >= GRID_COLS) gridCol = GRID_COLS - 1;
}

void Game::gridToScreen(int gridRow, int gridCol, int& screenX, int& screenY)
{
	screenX = gridCol * GRID_WIDTH + GRID_OFFSET_X;
	screenY = gridRow * GRID_HEIGHT + GRID_OFFSET_Y;
}

void Game::drawUI()
{
	// 绘制植物卡片
	IMAGE card1, card2, card3;
	::loadimage(&card1, L"../res/card_1.png");
	::loadimage(&card2, L"../res/card_2.png");
	::loadimage(&card3, L"../res/card_wallnut.png");

	// 绘制卡片
	::putimage(GAME_AREA_WIDTH + 10, 50, &card1);
	::putimage(GAME_AREA_WIDTH + 10, 150, &card2);
	::putimage(GAME_AREA_WIDTH + 10, 250, &card3);

	// 绘制选中状态
	if (selectedPlantType == 1) {
		setlinecolor(RGB(255, 255, 0));
		setlinestyle(PS_SOLID, 3);
		rectangle(GAME_AREA_WIDTH + 8, 48, GAME_AREA_WIDTH + 74, 138);
	}
	else if (selectedPlantType == 2) {
		setlinecolor(RGB(255, 255, 0));
		setlinestyle(PS_SOLID, 3);
		rectangle(GAME_AREA_WIDTH + 8, 148, GAME_AREA_WIDTH + 74, 238);
	}
	else if (selectedPlantType == 3) {
		setlinecolor(RGB(255, 255, 0));
		setlinestyle(PS_SOLID, 3);
		rectangle(GAME_AREA_WIDTH + 8, 248, GAME_AREA_WIDTH + 74, 338);
	}
}

void Game::drawGameStatus()
{
	// 绘制阳光数量
	settextcolor(RGB(255, 0, 0));
	settextstyle(20, 0, L"微软雅黑");
	TCHAR sunlightText[50];
	swprintf_s(sunlightText, L"阳光: %d", sunlight);
	outtextxy(GAME_AREA_WIDTH + 10, 10, sunlightText);

	// 绘制击杀数量
	TCHAR killText[50];
	swprintf_s(killText, L"击杀: %d/%d", zombiesKilled, zombiesToWin);
	outtextxy(GAME_AREA_WIDTH + 10, 35, killText);

}
