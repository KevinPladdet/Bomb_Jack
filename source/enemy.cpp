#include "precomp.h"
#include "enemy.h"
#include "player.h";

void Enemy::EnemyAnim(float deltaTime, int frames)
{
    if (animTimer.elapsed() > timePerFrame)
    {
        frameCount++;
        animTimer.reset();
        if (frameCount >= frames)
        {
            frameCount = 0;
        }
    }
}

void Enemy::Draw(Surface* surface, Sprite* enemySprite)
{
    enemySprite->SetFrame(frameCount);
    enemySprite->Draw(surface, pos.x, pos.y);
}

void Enemy::UFO_Move(Player* m_player, float deltaTime)
{
    // Const variables
    const int ufoSize = 52;
    const int mapLeft = blockSize;
    const int mapRight = SCRWIDTH - blockSize - ufoSize;
    const int mapTop = UI_OFFSET + blockSize;
    const int mapBottom = SCRHEIGHT - UI_OFFSET - blockSize - ufoSize;

    // Distance from player
    float distanceX = m_player->posX - f_posX;
    float distanceY = m_player->posY - f_posY;
    float distance = sqrtf(distanceX * distanceX + distanceY * distanceY);

    // Move towards player if close enough
    if (distance < detectionRadius && !m_player->gameOver && !m_player->stopAggroFromEnemies)
    {
        if (distance > 0.0f)
        {
            distanceX /= distance;
            distanceY /= distance;
        }

        f_posX += distanceX * moveSpeed * deltaTime;
        f_posY += distanceY * moveSpeed * deltaTime;
    }
    else
    {
        // Change direction randomly
        if (directionTimer.elapsed() > randomChangeTime)
        {
            directionTimer.reset();
            int randomDirection = rand() % 4;
            switch (randomDirection)
            {
            case 0: direction = int2(1, 0);  break; // Right
            case 1: direction = int2(-1, 0); break; // Left
            case 2: direction = int2(0, 1);  break; // Down
            case 3: direction = int2(0, -1); break; // Up
            }
        }

        f_posX += direction.x * moveSpeed * deltaTime;
        f_posY += direction.y * moveSpeed * deltaTime;
    }

    // Keep UFO inside of map
    if (f_posX < mapLeft) 
    { 
        f_posX = mapLeft; 
        direction.x = 1; 
    }
    else if (f_posX > mapRight)
    { 
        f_posX = mapRight; 
        direction.x = -1;
    }
    if (f_posY < mapTop)
    { 
        f_posY = mapTop;
        direction.y = 1;
    }
    else if (f_posY > mapBottom)
    { 
        f_posY = mapBottom;
        direction.y = -1;
    }

    // Update int2 pos for drawing sprite in Draw();
    pos.x = (int)f_posX;
    pos.y = (int)f_posY;
}

void Enemy::Orb_Move(float deltaTime)
{
    const int orbSize = 56;
    const int mapLeft = blockSize;
    const int mapRight = SCRWIDTH - blockSize - orbSize;
    const int mapTop = UI_OFFSET + blockSize;
    const int mapBottom = SCRHEIGHT - UI_OFFSET - blockSize - orbSize;
    
    // Randomly invert X or Y every 4 seconds (only for ORB)
    if (type == EnemyType::ORB)
    {
        if (directionTimer.elapsed() > randomChangeTime)
        {
            directionTimer.reset();

            if (rand() % 2 == 0)
            {
                orbVelX *= -1.0f;
            }
            else
            {
                orbVelY *= -1.0f;
            }
        }
    }

    float modifySpeed = 0.5;
    if (type == EnemyType::HORN)
    {
        modifySpeed = 2;
    }
    f_posX += orbVelX * moveSpeed * deltaTime * modifySpeed;
    f_posY += orbVelY * moveSpeed * deltaTime * modifySpeed;
    
    // Keep Orb inside of map
    if (f_posX < mapLeft)
    {
        f_posX = mapLeft;
        orbVelX *= -1.0f;
    }
    else if (f_posX > mapRight)
    {
        f_posX = mapRight;
        orbVelX *= -1.0f;
    }
    if (f_posY < mapTop)
    {
        f_posY = mapTop;
        orbVelY *= -1.0f;
    }
    else if (f_posY > mapBottom)
    {
        f_posY = mapBottom;
        orbVelY *= -1.0f;
    }

    // Update int2 pos for drawing sprite in Draw();
    pos.x = (int)f_posX;
    pos.y = (int)f_posY;
}