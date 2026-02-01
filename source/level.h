#pragma once

struct Block;
class AudioManager;
class Player;
class Bomb;
class Enemy;

struct LevelData
{
	char* blockLayout[26];
	char* bombLayout[9];
	char* enemyLayout[9];
};

class Level
{
public:
	Level(AudioManager* m_am);
	~Level();
	void SetupMap();
	void DrawLevel(Player* m_player, float deltaTime);
	void DrawBlocks();
	void DrawBombs(float deltaTime);
	void DrawEnemies(Player* m_player, float deltaTime);
	void LevelCompleted(Player* m_player);
	void CharLayouts(int currentLevel);
	void YouWon(Player* m_player);
	void RemoveMemoryLeaks();

	Surface* surface;

	static constexpr int blockSize = 32; // px size per block sprite
	static constexpr int entitySize = 64; // px size for bomb/entities sprites

	// Blocks
	int blockIndex = 0;
	static constexpr int blockAmount = 26*30;
	Block* blockPos[blockAmount] = { nullptr };
	
	// Bombs
	int bombIndex = 0;
	static constexpr int bombAmount = 9 * 9;
	Bomb* bombs[bombAmount] = { nullptr };

	// Enemies
	int enemyIndex = 0;
	static constexpr int enemyAmount = 9 * 9;
	Enemy* enemies[enemyAmount] = { nullptr };

	// Level variables
	int currentLevel = 1;

	// Can toggle this to enable hitboxes
	bool enable_debugging = false;

	// Winning the game
	bool wonGame = false;

private:
	char blockLayout[26][31] =
	{
		"1%%%%%%%%%%%%%%%%%%%%%%%%%%%%2",
		"#----------------------------#",
		"#----------------------------#",
		"#----------------------------#",
		"#----------------------------#",
		"#---------------5%%%%%6------#",
		"#----------------------------#",
		"#----------------------------#",
		"#-----5%%6-------------------#",
		"#----------------------------#",
		"#----------------------------#",
		"#----------------------------#",
		"#----------------------------#",
		"#----------------------------#",
		"#----------------------------#",
		"#----------------------------#",
		"#------------5%%%%6----------#",
		"#----------------------------#",
		"#----------------------------#",
		"#---5%%6---------------------#",
		"#----------------------------#",
		"#----------------------------#",
		"#----------------5%%%%%%%6---#",
		"#----------------------------#",
		"#----------------------------#",
		"3%%%%%%%%%%%%%%%%%%%%%%%%%%%%4"
	};

	int entityXSpacing = 40; // px space between each char in X
	int entityYSpacing = 23; // px space between each char in Y

	char bombLayout[9][10] =
	{
		"-BBB--BBB",
		"---------",
		"----BBBB-",
		"B-------B",
		"B-------B",
		"B-------B",
		"B-------B",
		"-----BBB-",
		"-BBB-----"
	};

	char enemyLayout[9][10] =
	{
		"---------",
		"-U-----O-",
		"---------",
		"---------",
		"---------",
		"---------",
		"---------",
		"---------",
		"---------"
	};

	// UI Sprites
	Sprite* backgroundSprite = nullptr;
	Sprite* youWonSprite = nullptr;

	// Char Layout Sprites
	Sprite* blockSprite = nullptr;
	Sprite* bombSprite = nullptr;
	Sprite* ufoSprite = nullptr;
	Sprite* orbSprite = nullptr;
	Sprite* hornSprite = nullptr;

	AudioManager* m_am = nullptr;
};