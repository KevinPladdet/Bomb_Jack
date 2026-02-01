#pragma once

class Bomb
{
public:
    Bomb(int2 _pos) { pos = _pos; }

    void StartExplosion();
    void BombAnim(float deltaTime);
    void Draw(Surface* surface, Sprite* bombSprite);
    
    int2 pos;
    bool exploding = false;
    bool finished = false;

private:
    Timer animTimer;
    static constexpr float timePerFrame = 0.10f;
    int frameCount = 4;
};