#include "precomp.h"
#include "player.h"
#include "level.h"
#include "audiomanager.h"
#include "block.h"
#include "bomb.h"
#include "enemy.h"
#include <iostream>

//#define colorAssert(expr, color)\
//if (!expr)\
//{\
//std::cerr("Assert failed "##__FILE__"  "##__LINE__);\
//}\

Player::Player(Level* m_level, AudioManager* m_am)
	: 
	m_level(m_level),
	m_am(m_am)
{
	playerSprite = new Sprite(new Surface("assets/Jack_Spritesheet_64.png"), 24);
	playerLivesSprite = new Sprite(new Surface("assets/Jack_Spritesheet_64.png"), 24);
	youLoseSprite = new Sprite(new Surface("assets/YouLose_Sprite.png"), 1);
	posX = (SCRWIDTH / 2) - playerSize + playerOffset; // Puts player exactly in the middle
	posY = SCRHEIGHT / 2;
	speed = 0.5f;
	playerLivesSprite->SetFrame(11); // Lives frame
	/*colorAssert(false);*/
}

Player::~Player()
{
	delete playerSprite;
	delete playerLivesSprite;
	delete youLoseSprite;
	
	playerSprite = nullptr;
	playerLivesSprite = nullptr;
	youLoseSprite = nullptr;
}

void Player::Update(float deltaTime)
{
	// Toggle to enable_debug (if enabled will have Box drawn for multiple hitboxes)
	if (GetAsyncKeyState('P') & 0x1001)
	{
		if (m_level->enable_debugging)
		{
			std::cout << "\nDisabled Debugging Hitboxes" << "\n";
			m_level->enable_debugging = false;
		}
		else
		{
			std::cout << "\nEnabled Debugging Hitboxes" << "\n";
			m_level->enable_debugging = true;
		}
	}

	playerSprite->SetFrame(0); // Idle frame for not jumping
	if (jumping) { playerSprite->SetFrame(9); } // Idle frame for jumping
	if (!jumping && !canJumpAgain) { playerSprite->SetFrame(17); } // Idle frame for when player falls down in air

	const bool spaceHeld = (GetAsyncKeyState(VK_SPACE) & 0x8000);

	const bool powerJump = (GetAsyncKeyState(VK_SPACE) & 0x8000) && (GetAsyncKeyState('W') & 0x8000) ||
					 (GetAsyncKeyState(VK_SPACE) & 0x8000) && (GetAsyncKeyState(VK_UP) & 0x8000);

	// Change jumpHeight depending on if it is a powerJump
	if (powerJump)
	{
		jumpHeight = powerJumpHeight / powerJumpSpeed;
	}

	if (spaceHeld)
	{
		if (!jumping && canJumpAgain && !usingCape)
		{
			jumpTimer.reset();
			waitToUseCapeTimer.reset();
			canJumpAgain = false;
			jumpHeight = defaultJumpHeight / normalJumpSpeed; // Reset jumpHeight in case it was a powerJump
			jumping = true;
			jumpKeyReleased = false;
			// Reset speed acceleration
			speedOverTime = 1.f; 
			speedAcceleratorTimer.reset();
		}
		else // Cape mechanic to slow falling
		{
			if (jumpKeyReleased && (waitToUseCapeTimer.elapsed() >= 0.25f))
			{
				usingCape = true;
				jumping = false;
				playerSprite->SetFrame(10);
			}
		}
	}
	else
	{
		// Can only use the cape after spacebar/jumpKey has been released
		jumpKeyReleased = true;
		usingCape = false;
	}

	if (GetAsyncKeyState('A') & 0x08000 || GetAsyncKeyState(VK_LEFT) & 0x08000)
	{
		PlayerAnim(LEFT);
		if (!canJumpAgain)
		{
			playerSprite->SetFrame(16); // Anim for when player moves in the air
		}
		LoopBlockCollision(posX, -speed * deltaTime, false);
	}

	if (GetAsyncKeyState('D') & 0x08000 || GetAsyncKeyState(VK_RIGHT) & 0x08000)
	{
		PlayerAnim(RIGHT);
		if (!canJumpAgain)
		{
			playerSprite->SetFrame(14); // Anim for when player moves in the air
		}
		LoopBlockCollision(posX, +speed * deltaTime, false);
	}
	
	// Jumping up
	if (jumping)
	{
		if (jumpTimer.elapsed() >= jumpHeight)
		{
			jumping = false;
			speedOverTime = 0.5f;
			speedAcceleratorTimer.reset();
		}
		// Every 0.1s decrease speedOverTime
		if ((speedAcceleratorTimer.elapsed() >= 0.5) && speedOverTime >= 0.1)
		{
			speedAcceleratorTimer.reset();
			speedOverTime -= 0.1;
		}

		// jumpVelocity for a normal jump
		float jumpVelocity = -speed * normalJumpSpeed * deltaTime;

		// jumpVelocity for a powerJump
		if (jumpHeight == powerJumpHeight / powerJumpSpeed)
		{   
			jumpVelocity = -speed * powerJumpSpeed * deltaTime;
		}
		Jumping(posY, (jumpVelocity * speedOverTime));
	}
	
	// Gravity / Falling down automatically
	if (!jumping)
	{
		// Every 0.1s increase speedOverTime
		if ((speedAcceleratorTimer.elapsed() >= 0.1) && speedOverTime < 1.0) 
		{
			speedAcceleratorTimer.reset();
			speedOverTime += 0.1;
		}
		float fallSpeed;
		if (usingCape)
		{
			fallSpeed = speed * 0.25f; // When cape is enabled fall with 25% speed
		}
		else
		{
			fallSpeed = speed * speedOverTime;
		}
		canJumpAgain = false; // Makes it so you can't jump again while falling mid air
		LoopBlockCollision(posY, +fallSpeed * deltaTime, true);
	}
	
	if (!m_level->wonGame && !gameOver)
	{
		// Check for collision with picking up bombs
		LoopBombCollision();
		// Check for collision with enemies
		LoopEnemyCollision();
		// Stop drawing player if all levels are finished or player died
		playerSprite->Draw(surface, posX, posY);
	}

	// Debugging hitboxes
	if (m_level->enable_debugging)
	{
		surface->Box(posX + playerOffset, posY, posX + 64, posY + 64 - 2, 0x00FF00);
	}
	
	// Lives UI
	int maxLives = 3;
	int barX = 0;
	int barY = SCRHEIGHT - playerSize;
	int barWidth = maxLives * playerSize;
	int barHeight = playerSize;
	surface->Bar(barX, barY, barX + barWidth, barY + barHeight, 0x000000); // Clear the entire lives area
	for (int i = 0; i < lives; ++i)
	{
		playerLivesSprite->Draw(surface, playerSize* i, SCRHEIGHT - playerSize);
	}

	if (gameOver)
	{
		youLoseSprite->Draw(surface, 0, UI_OFFSET);
	}
}

void Player::PlayerAnim(PlayerAnimations direction)
{
	if (animTimer.elapsed() > timePerFrame)
	{
		animIndex++;
		animIndex = animIndex % 4;
		animTimer.reset();
	}

	switch (direction)
	{
	case RIGHT:
		frameCount = 1; // Right Move Animation
		break;
	case LEFT:
		frameCount = 5; // Left Move Animation
		break;
	}

	playerSprite->SetFrame(frameCount + animIndex);
}

bool Player::CheckCollisionAABB(Block* block, int tileSize)
{
	return (posX + playerOffset < block->pos.x + tileSize &&
			posX + playerSize > block->pos.x &&
			posY < block->pos.y + tileSize &&
			posY + (playerSize - 2) > block->pos.y); // There is -2 so the Y hitbox is 2px smaller (this makes it so the player can go under the bottom row blocks too)
}

void Player::LoopBlockCollision(float& pos, float speed, bool vertical)
{
	pos += speed;

	for (int i = 0; i < m_level->blockIndex; ++i)
	{
		if (CheckCollisionAABB(m_level->blockPos[i], m_level->blockSize))
		{
			pos -= speed;
			
			// Only reset canJumpAgain when hitting top/bottom of a block instead of left/right
			if (vertical)
			{
				canJumpAgain = true;
			}
			break;
		}
	}
}

void Player::LoopBombCollision()
{
	for (int i = 0; i < m_level->bombIndex; ++i)
	{
		Bomb* bomb = m_level->bombs[i];
		if (bomb && !bomb->exploding && !bomb->finished)
		{
			// AABB collision check with player and bombs
			if (posX + playerOffset < bomb->pos.x + m_level->entitySize &&
				posX + playerSize > bomb->pos.x &&
				posY < bomb->pos.y + m_level->entitySize &&
				posY + (playerSize - 2) > bomb->pos.y) // It's -2 because otherwise the player hits his head while walking under the lowest blocks
			{
				m_am->PlaySFX("sfx/bomb_pickup_sfx.mp3", 0.5f);
				score += explosionScore;
				std::cout << "\nScore: " << score << "\n";
				bombs_picked_up++;
				bomb->StartExplosion();
				// Level Completed
				if (bombs_picked_up == bombsToCompleteLevel)
				{
					invincible = true;
					enemy_iFrames.reset();
					m_level->LevelCompleted(this);
					bombs_picked_up = 0;
					// Put player in the middle of the screen
					jumping = false; // Reset jumping velocity
					posX = (SCRWIDTH / 2) - playerSize + playerOffset;
					posY = SCRHEIGHT / 2;
				}
			}
		}
	}
}

void Player::LoopEnemyCollision()
{
	if (enemy_iFrames.elapsed() > iFrames)
	{
		invincible = false;
		enemy_iFrames.reset();
	}

	for (int i = 0; i < m_level->enemyIndex; ++i)
	{
		Enemy* enemy = m_level->enemies[i];
		// AABB collision check with player and enemies
		if (posX + playerOffset < enemy->pos.x + m_level->entitySize &&
			posX + playerSize > enemy->pos.x &&
			posY < enemy->pos.y + m_level->entitySize &&
			posY + (playerSize - 2) > enemy->pos.y) // It's -2 because otherwise the player hits his head while walking under the lowest blocks
		{
			if (!invincible)
			{
				lives--;
				invincible = true;
				enemy_iFrames.reset();
				if (lives >= 2)
				{
					m_am->PlaySFX("sfx/hurt_sfx.mp3", 0.5f);
					std::cout << "\nYou got hit by an enemy, " << lives << " lives remaining!" << "\n";
				}
				else if (lives >= 1)
				{
					m_am->PlaySFX("sfx/hurt_sfx.mp3", 0.5f);
					std::cout << "\nYou got hit by an enemy, " << lives << " life remaining!" << "\n";
				}
				else
				{
					m_am->PlaySFX("sfx/game_over_sfx.mp3", 1.0f);
					std::cout << "\n- - - - - - - GAME OVER - - - - - - -\n";
					std::cout << "You ran out of lives and died!\n";
					std::cout << "Total Score: " << score << "\n";
					std::cout << "\nPress 'Enter' to close the game\n";
					gameOver = true; // TODO: Add more SFX to BombJack
				}
			}
		}
	}
}

void Player::Jumping(float& pos, float speed)
{
	pos += speed;

	for (int i = 0; i < m_level->blockIndex; ++i)
	{
		if (CheckCollisionAABB(m_level->blockPos[i], m_level->blockSize))
		{
			pos -= speed;
			jumping = false;
			speedOverTime = 0.5f;
			speedAcceleratorTimer.reset();
			break;
		}
	}
}