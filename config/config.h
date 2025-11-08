
// 窗口设置
#define WINDOW_WIDTH 1050
#define WINDOW_HEIGHT 630

// 游戏区域设置
#define GAME_AREA_WIDTH 800
#define GAME_AREA_HEIGHT 600
#define GRID_WIDTH 80
#define GRID_HEIGHT 126
#define GRID_ROWS 5
#define GRID_COLS 9

//偏移量
#define GRID_OFFSET_X 240 
#define GRID_OFFSET_Y 0

// 背景设置
#define BACK_H 600
#define BACK_W 1200
#define BACK_MOVE_TIMER 1
#define BACK_MOVE_INTERVAL 10


// 植物设置
#define PLANT_WIDTH 100
#define PLANT_HEIGHT 60
#define PEA_SHOOTER_COST 100

#define SUNFLOWER_COST 25
#define SUNFLOWER_HEALTH 50
#define SUNFLOWER_PRODUCTION_INTERVAL 150

#define WALLNUT_COST 50

#define	CARD_WIDTH 64
#define CARD_HEIGHT 89


// 僵尸设置
#define ZOMBIE_WIDTH 85
#define ZOMBIE_HEIGHT 120
#define ZOMBIE_SPEED 1
#define ZOMBIE_HEALTH 100

#define CZOMBIE_WIDTH 75
#define CZOMBIE_HEIGHT 139
#define CZOMBIE_SPEED 1
#define CZOMBIE_HEALTH 150

// 子弹设置
#define PEA_WIDTH 37
#define PEA_HEIGHT 34
#define PEA_SPEED  6
#define PEA_DAMAGE 25
#define PEA_INTERVAL 1000

// 阳光设置
#define SUN_WIDTH 78
#define SUN_HEIGHT 78
#define SUN_VALUE 25
#define SUN_SPAWN_INTERVAL 4000 

// 游戏状态
#define GAME_RUNNING 0
#define GAME_PAUSED 1
#define GAME_OVER 2
#define GAME_WIN 3

#define GAME_WIN_DATA 25
// 消息类型
#define EX_MOUSE 1
#define EX_KEY 2
#define EX_WINDOW 8

// 定时器ID
#define GAME_UPDATE_TIMER 2
#define ZOMBIE_SPAWN_TIMER 3
#define SUN_SPAWN_TIMER 4
#define PEA_MOVE_TIME 5
