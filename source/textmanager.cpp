#include "precomp.h"
#include "textmanager.h"

TextManager::TextManager()
{
	textFont_Sprite = new Sprite(new Surface("assets/Font_Black.png"), 38);
}

TextManager::~TextManager()
{
	delete textFont_Sprite;
	textFont_Sprite = nullptr;
}

void TextManager::DrawText(Surface* surface, int2 position, int2 size, string& text)
{
	Sprite& tempSprite = *textFont_Sprite;

	for (int i = 0; i < text.size(); i++)
	{

		switch (text[i])
		{
		case ' ':
			spriteNumber = 37;
			break;
		case 'a':
			spriteNumber = 11;
			break;
		case 'b':
			spriteNumber = 12;
			break;
		case 'c':
			spriteNumber = 13;
			break;
		case 'd':
			spriteNumber = 14;
			break;
		case 'e':
			spriteNumber = 15;
			break;
		case 'f':
			spriteNumber = 16;
			break;
		case 'g':
			spriteNumber = 17;
			break;
		case 'h':
			spriteNumber = 18;
			break;
		case 'i':
			spriteNumber = 19;
			break;
		case 'j':
			spriteNumber = 20;
			break;
		case 'k':
			spriteNumber = 21;
			break;
		case 'l':
			spriteNumber = 22;
			break;
		case 'm':
			spriteNumber = 23;
			break;
		case 'n':
			spriteNumber = 24;
			break;
		case 'o':
			spriteNumber = 25;
			break;
		case 'p':
			spriteNumber = 26;
			break;
		case 'q':
			spriteNumber = 27;
			break;
		case 'r':
			spriteNumber = 28;
			break;
		case 's':
			spriteNumber = 29;
			break;
		case 't':
			spriteNumber = 30;
			break;
		case 'u':
			spriteNumber = 31;
			break;
		case 'v':
			spriteNumber = 32;
			break;
		case 'w':
			spriteNumber = 33;
			break;
		case 'x':
			spriteNumber = 34;
			break;
		case 'y':
			spriteNumber = 35;
			break;
		case 'z':
			spriteNumber = 36;
			break;
		case '0':
			spriteNumber = 0;
			break;
		case '1':
			spriteNumber = 1;
			break;
		case '2':
			spriteNumber = 2;
			break;
		case '3':
			spriteNumber = 3;
			break;
		case '4':
			spriteNumber = 4;
			break;
		case '5':
			spriteNumber = 5;
			break;
		case '6':
			spriteNumber = 6;
			break;
		case '7':
			spriteNumber = 7;
			break;
		case '8':
			spriteNumber = 8;
			break;
		case '9':
			spriteNumber = 9;
			break;

		default:
			spriteNumber = 37;
			break;
		}

		tempSprite.SetFrame(spriteNumber);
		tempSprite.DrawScaled(position.x + i * size.x, position.y, size.x, size.y, surface);
	}
}