#pragma once

class Player;

enum class EnemyType
{
	UFO,
	ORB,
	HORN
};

class Enemy
{
public:

	Enemy(int2 _pos, EnemyType _type)
	{
		pos = _pos;
		f_posX = (float)_pos.x;
		f_posY = (float)_pos.y;
		type = _type;

		// Randomize starting direction
		static const int2 directions[4] = 
		{ {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

		direction = directions[rand() % 4];

		if (type == EnemyType::ORB)
		{
			orbVelX = (rand() % 2 == 0 ? 1.0f : -1.0f);
			orbVelY = (rand() % 2 == 0 ? 1.0f : -1.0f);
		}
	}

	void EnemyAnim(float deltaTime, int frames);
	void Draw(Surface* surface, Sprite* enemySprite);
	void UFO_Move(Player* m_player, float deltaTime);
	void Orb_Move(float deltaTime);
	EnemyType GetType() const { return type; }

	int2 pos;
	// Create floats for smoother movement
	float f_posX, f_posY;

private:
	EnemyType type;

	const int blockSize = 32;

	// Enemy Animation
	Timer animTimer;
	static constexpr float timePerFrame = 0.10f;
	int frameCount = 0;

	// Enemy Movement
	Timer directionTimer;
	static constexpr float randomChangeTime = 4.0f; // Change direction every 4s
	static constexpr float moveSpeed = 0.2f;
	static constexpr float detectionRadius = 250.0f;

	// Orb velocity
	float orbVelX = 0.25f;
	float orbVelY = 0.25f;

	int2 direction = int2(0, 0); // Random movement direction
};