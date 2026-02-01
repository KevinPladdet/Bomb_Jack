#pragma once
#include "object.h"

class Level;
class AudioManager;
struct Block;

class Player : public Object
{
public:

	enum PlayerAnimations
	{
		RIGHT,
		LEFT
	};

	Player(Level* m_level, AudioManager* m_am);
	~Player();
	void Update(float deltaTime);
	void PlayerAnim(PlayerAnimations direction);
	bool CheckCollisionAABB(Block* block, int tileSize);
	void LoopBlockCollision(float& pos, float speed, bool vertical);
	void LoopBombCollision();
	void LoopEnemyCollision();
	void Jumping(float& pos, float speed);

	Surface* surface;
	
	static constexpr int playerSize = 64;
	static constexpr int playerOffset = 12; // The left of each sprite has 12px transparency

	// Score
	int score = 0;
	static constexpr int explosionScore = 100;
	int bombs_picked_up = 0;
	static constexpr int bombsToCompleteLevel = 24;  // When 24 bombs are picked up, level is completed

	// Game Over / Colliding with enemy
	bool gameOver = false;
	bool stopAggroFromEnemies = false;

private:

	bool jumping = false;
	bool canJumpAgain = true;
	Timer jumpTimer;
	Timer waitToUseCapeTimer;
	float jumpHeight = 1.05;
	float defaultJumpHeight = 1.05;
	float powerJumpHeight = 1.65;
	float powerJumpSpeed = 1.75; // How fast the player jumps up with a powerJump
	float normalJumpSpeed = 1.25; // How fast the player jumps up with a normal jump

	// Cape
	bool usingCape = false;
	bool jumpKeyReleased = false;

	// Speed acceleration over time
	float speedOverTime = 1;
	Timer speedAcceleratorTimer;

	// Player Animation
	Timer animTimer;
	static constexpr float timePerFrame = 0.2; // Time in between animation frames
	int animIndex = 0;
	int frameCount = 0;

	// Enemies
	Timer enemy_iFrames;
	static constexpr float iFrames = 1; // Invincibility frames for player when colliding with enemies
	bool invincible = false;

	// Player Health
	int lives = 3;

	Sprite* playerSprite;
	Sprite* playerLivesSprite;
	Sprite* youLoseSprite;

	Level* m_level = nullptr;
	AudioManager* m_am = nullptr;
};