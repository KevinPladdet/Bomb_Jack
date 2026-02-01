#include "precomp.h"
#include "level.h"
#include "audiomanager.h"
#include "block.h"
#include "player.h"
#include "bomb.h"
#include "enemy.h"
#include <iostream>

Level::Level(AudioManager* m_am)
	:
	m_am(m_am)
{
	backgroundSprite = new Sprite(new Surface("assets/Backgrounds.png"), 5);
	youWonSprite = new Sprite(new Surface("assets/YouWon_Sprite.png"), 1);
	blockSprite = new Sprite(new Surface("assets/Blocks_32.png"), 8);
	bombSprite = new Sprite(new Surface("assets/Bombs_Spritesheet_64.png"), 7);
	ufoSprite = new Sprite(new Surface("assets/UFO_64.png"), 6);
	orbSprite = new Sprite(new Surface("assets/Orb_64.png"), 7);
	hornSprite = new Sprite(new Surface("assets/Horn_64.png"), 4);
	SetupMap();
}

Level::~Level()
{
	delete backgroundSprite;
	delete youWonSprite;
	delete blockSprite;
	delete bombSprite;
	delete ufoSprite;
	delete orbSprite;
	delete hornSprite;
	
	backgroundSprite = nullptr;
	youWonSprite = nullptr;
	blockSprite = nullptr;
	bombSprite = nullptr;
	ufoSprite = nullptr;
	orbSprite = nullptr;
	hornSprite = nullptr;

	//  Delete all blocks in blockPos (used for saving int2 of tiles with collisions)
	for (int i = 0; i < blockIndex; ++i)
	{
		delete blockPos[i];
		blockPos[i] = nullptr;
	}

	// Delete all bombs in bombs (used for saving int2 of bombs with collisions)
	for (int i = 0; i < bombIndex; ++i)
	{
		delete bombs[i];
		bombs[i] = nullptr;
	}

	// Delete all enemies in enemies (used for saving int2 of enemies with collisions)
	for (int i = 0; i < enemyIndex; ++i)
	{
		delete enemies[i];
		enemies[i] = nullptr;
	}
}

void Level::SetupMap()
{
	for (int x = 0; x < 30; ++x)
	{
		for (int y = 0; y < 26; ++y)
		{
			if (blockLayout[y][x] != '-')
			{
				Block* block = new Block(int2((blockSize * x), ((blockSize * y) + UI_OFFSET)));
				blockPos[blockIndex] = block;
				blockIndex++;
			}
		}
	}

	// Have to initialize them here instead of below, otherwise I get an error
	int bombPosX = 0;
	int bombPosY = 0;

	for (int x = 0; x < 9; ++x)
	{
		for (int y = 0; y < 9; ++y)
		{
			if (bombLayout[y][x] == 'B')
			{
				bombPosX = (entitySize * x) + blockSize + (x * entityXSpacing);
				bombPosY = (entitySize * y) + UI_OFFSET + blockSize + (y * entityYSpacing);

				bombs[bombIndex] = new Bomb(int2(bombPosX, bombPosY));
				bombIndex++;
			}
		}
	}

	// Have to initialize them here instead of below, otherwise I get an error
	int ufoPosX = 0;
	int ufoPosY = 0;
	int ufoOffset = 12;

	int orbPosX = 0;
	int orbPosY = 0;
	int orbOffset = 8;

	int hornPosX = 0;
	int hornPosY = 0;
	int hornOffsetX = 16;
	int hornOffsetY = 12;

	for (int x = 0; x < 9; ++x)
	{
		for (int y = 0; y < 9; ++y)
		{
			// UFO Enemy
			if (enemyLayout[y][x] == 'U')
			{
				ufoPosX = (entitySize * x) + blockSize + (x * entityXSpacing);
				ufoPosY = (entitySize * y) + UI_OFFSET + blockSize + (y * entityYSpacing) + ufoOffset;

				enemies[enemyIndex] = new Enemy(int2(ufoPosX, ufoPosY), EnemyType::UFO);
				enemyIndex++;
			}
			// Orb Enemy
			if (enemyLayout[y][x] == 'O')
			{
				orbPosX = (entitySize * x) + blockSize + (x * entityXSpacing) + orbOffset;
				orbPosY = (entitySize * y) + UI_OFFSET + blockSize + (y * entityYSpacing) + orbOffset;

				enemies[enemyIndex] = new Enemy(int2(orbPosX, orbPosY), EnemyType::ORB);
				enemyIndex++;
			}
			// Horn Enemy
			if (enemyLayout[y][x] == 'H')
			{
				hornPosX = (entitySize * x) + blockSize + (x * entityXSpacing) + hornOffsetX;
				hornPosY = (entitySize * y) + UI_OFFSET + blockSize + (y * entityYSpacing) + hornOffsetY;

				enemies[enemyIndex] = new Enemy(int2(hornPosX, hornPosY), EnemyType::HORN);
				enemyIndex++;
			}
		}
	}
}

void Level::DrawLevel(Player* m_player, float deltaTime)
{
	backgroundSprite->Draw(surface, 0, UI_OFFSET);
	DrawBlocks();
	DrawBombs(deltaTime);
	DrawEnemies(m_player, deltaTime);
	if (wonGame)
	{
		youWonSprite->Draw(surface, 0, UI_OFFSET);
	}
}

void Level::DrawBlocks()
{
	for (int x = 0; x < 30; ++x)
	{
		for (int y = 0; y < 26; ++y)
		{
			bool drawBlock = true;

			switch (blockLayout[y][x])
			{
			case '#': blockSprite->SetFrame(3); break;
			case '%': blockSprite->SetFrame(1); break;
			case '1': blockSprite->SetFrame(7); break;
			case '2': blockSprite->SetFrame(5); break;
			case '3': blockSprite->SetFrame(4); break;
			case '4': blockSprite->SetFrame(6); break;
			case '5': blockSprite->SetFrame(0); break;
			case '6': blockSprite->SetFrame(2); break;
			case '-': drawBlock = false; break; // Don't draw "-"
			default:
				std::cout << "No output for blockLayout char in DrawLevel():" << blockLayout[y][x] << "\n";
				drawBlock = false;
				break;
			}

			if (drawBlock) // Draw if it isn't "-"
			{
				blockSprite->Draw(surface, (blockSize * x), (blockSize * y) + UI_OFFSET);
			}
		}
	}
}

void Level::DrawBombs(float deltaTime)
{
	for (int i = 0; i < bombIndex; ++i)
	{
		if (bombs[i] && !bombs[i]->finished)
		{
			bombs[i]->BombAnim(deltaTime);
			bombs[i]->Draw(surface, bombSprite);

			// If enable_debugging is true, draw a green hitbox around bomb
			if (enable_debugging)
			{
				surface->Box(bombs[i]->pos.x, bombs[i]->pos.y, bombs[i]->pos.x + entitySize, bombs[i]->pos.y + entitySize, 0x00FF00);
			}
		}
	}
}

void Level::DrawEnemies(Player* m_player, float deltaTime)
{
	int ufoOffset = 12;
	int orbOffset = 8;
	int hornOffsetX = 16;
	int hornOffsetY = 12;

	for (int i = 0; i < enemyIndex; ++i)
	{
		Enemy* enemy = enemies[i];

		switch (enemy->GetType())
		{
		case EnemyType::UFO:
			enemy->UFO_Move(m_player, deltaTime);
			enemy->EnemyAnim(deltaTime, 6);
			enemy->Draw(surface, ufoSprite);

			if (enable_debugging)
			{
				surface->Box(enemies[i]->pos.x, enemies[i]->pos.y + ufoOffset, enemies[i]->pos.x + entitySize, enemies[i]->pos.y + entitySize, 0x00FF00);
			}
			break;

		case EnemyType::ORB:
			enemy->Orb_Move(deltaTime);
			enemy->EnemyAnim(deltaTime, 7);
			enemy->Draw(surface, orbSprite);

			if (enable_debugging)
			{
				surface->Box(enemies[i]->pos.x + orbOffset, enemies[i]->pos.y + orbOffset, enemies[i]->pos.x + entitySize, enemies[i]->pos.y + entitySize, 0x00FF00);
			}
			break;

		case EnemyType::HORN:
			enemy->Orb_Move(deltaTime);
			enemy->EnemyAnim(deltaTime, 4);
			enemy->Draw(surface, hornSprite);

			if (enable_debugging)
			{
				surface->Box(enemies[i]->pos.x + hornOffsetX, enemies[i]->pos.y + hornOffsetY, enemies[i]->pos.x + entitySize, enemies[i]->pos.y + entitySize, 0x00FF00);
			}
			break;
		}
	}
}

void Level::LevelCompleted(Player* m_player)
{
	if (currentLevel == 5)
	{
		YouWon(m_player);
	}
	else
	{
		RemoveMemoryLeaks();
		currentLevel++;
		backgroundSprite->SetFrame(currentLevel - 1); // Its -1 because the frame starts at 0 for the first level

		// Changes blockLayout and entitiesLayout to layouts of new level
		CharLayouts(currentLevel);

		// Delete collision int2's of previous level
		blockIndex = 0;
		bombIndex = 0;
		enemyIndex = 0;

		// Save new collision int2's of block and bomb layouts
		SetupMap();
	}
}

void Level::CharLayouts(int currentLevel)
{
	#pragma region Level_2
	constexpr LevelData LevelData2
	{
		{
			"1%%%%%%%%%%%%%%%%%%%%%%%%%%%%2",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#5%%6--------------------5%%6#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#---5%%%%6----------5%%%%6---#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#------5%%%%6----5%%%%6------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"3%%%%%%%%%%%%%%%%%%%%%%%%%%%%4"
		},
		{
		"---BBB---",
		"BBB---BBB",
		"---BBB---",
		"---------",
		"-BBB-BBB-",
		"---------",
		"-BBB-BBB-",
		"---------",
		"---------"
		},
		{
		"---------",
		"O--------",
		"---------",
		"-------U-",
		"---------",
		"---------",
		"---------",
		"---------",
		"------H--"
		}
	};
	#pragma endregion Level_2

	#pragma region Level_3
	constexpr LevelData LevelData3
	{
		{
			"1%%%%%%%%%%%%%%%%%%%%%%%%%%%%2",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#------5%%%%6----5%%%%6------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#------------5%%6------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#--5%%6----------------5%%6--#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"3%%%%%%%%%%%%%%%%%%%%%%%%%%%%4"
		},
		{
		"BB-----BB",
		"--BB-BB--",
		"---------",
		"---B-B---",
		"---B-B---",
		"---B-B---",
		"BBB---BBB",
		"---------",
		"--BB-BB--"
		},
		{
		"------H--",
		"H--------",
		"---------",
		"---------",
		"---------",
		"---------",
		"---------",
		"---------",
		"----O---U"
		}
	};
	#pragma endregion Level_3

	#pragma region Level_4
	constexpr LevelData LevelData4
	{
		{
			"1%%%%%%%%%%%%%%%%%%%%%%%%%%%%2",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#---5%%6-------------5%%6----#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#---5%%6--------------5%%6---#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"3%%%%%%%%%%%%%%%%%%%%%%%%%%%%4"
		},
		{
		"---------",
		"BBB---BBB",
		"---------",
		"---------",
		"BBB---BBB",
		"---------",
		"-BBB-BBB-",
		"---------",
		"BBB---BBB"
		},
		{
		"----U----",
		"-H-------",
		"---------",
		"---------",
		"---------",
		"---------",
		"---------",
		"---------",
		"U-------O"
		}
	};
	#pragma endregion Level_4

	#pragma region Level_5
	constexpr LevelData LevelData5
	{
		{
			"1%%%%%%%%%%%%%%%%%%%%%%%%%%%%2",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"#----------------------------#",
			"3%%%%%%%%%%%%%%%%%%%%%%%%%%%%4"
		},
		{
		"---------",
		"-B-B-B-B-",
		"-B-B-B-B-",
		"-B-B-B-B-",
		"---------",
		"-B-B-B-B-",
		"-B-B-B-B-",
		"-B-B-B-B-",
		"---------"
		},
		{
		"U--H----U",
		"-----U---",
		"---------",
		"-O-------",
		"-------H-",
		"---------",
		"---------",
		"---------",
		"--------O"
		}
	};
	#pragma endregion Level_5

	LevelData datas[4]{ LevelData2, LevelData3, LevelData4, LevelData5};
	const LevelData& current = datas[currentLevel - 2]; // Its -2 because the index of LevelData2 starts at 0 for example
	
	for (int y = 0; y < 26; ++y)
	{
		strncpy(blockLayout[y], current.blockLayout[y], 31);
	}

	for (int y = 0; y < 9; ++y)
	{
		strncpy(bombLayout[y], current.bombLayout[y], 10);
	}

	for (int y = 0; y < 9; ++y)
	{
		strncpy(enemyLayout[y], current.enemyLayout[y], 10);
	}
}

void Level::YouWon(Player* m_player)
{
	m_am->PlaySFX("sfx/you_won_sfx.mp3", 1.0f);
	std::cout << "\n- - - - - - - - YOU WON - - - - - - - -\n";
	std::cout << "You succesfully collected every bomb!\n";
	std::cout << "Total Score: " << m_player->score << "\n";
	std::cout << "\nPress 'Enter' to close the game\n";

	m_player->stopAggroFromEnemies = true; // Stops enemies with detection to detect player
	wonGame = true;
}

void Level::RemoveMemoryLeaks()
{
	//  Delete all blocks in blockPos (used for saving int2 of tiles with collisions)
	for (int i = 0; i < blockIndex; ++i)
	{
		delete blockPos[i];
		blockPos[i] = nullptr;
	}

	// Delete all bombs in bombs (used for saving int2 of bombs with collisions)
	for (int i = 0; i < bombIndex; ++i)
	{
		delete bombs[i];
		bombs[i] = nullptr;
	}

	// Delete all enemies in enemies (used for saving int2 of enemies with collisions)
	for (int i = 0; i < enemyIndex; ++i)
	{
		delete enemies[i];
		enemies[i] = nullptr;
	}
}