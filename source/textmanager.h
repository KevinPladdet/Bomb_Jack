#pragma once

class TextManager
{
public:
	TextManager();
	~TextManager();
	void DrawText(Surface* surface, int2 position, int2 size, string& text);

private:
	int spriteNumber = 0;

	Sprite* textFont_Sprite = nullptr;
};