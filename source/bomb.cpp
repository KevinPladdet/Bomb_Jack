#include "precomp.h"
#include "bomb.h"

void Bomb::StartExplosion()
{
    exploding = true;
    animTimer.reset();
}

void Bomb::BombAnim(float deltaTime)
{
    if (!exploding || finished) return;

    if (animTimer.elapsed() > timePerFrame)
    {
        frameCount++;
        animTimer.reset();
        if (frameCount >= 6)
        {
            finished = true;
        }
    }
}

void Bomb::Draw(Surface* surface, Sprite* bombSprite)
{
    if (finished) return;

    if (exploding)
    {
        bombSprite->SetFrame(frameCount);
    }
    else 
    {
        bombSprite->SetFrame(1); // Idle bomb frame (if not ignited)
    }
    bombSprite->Draw(surface, pos.x, pos.y);
}