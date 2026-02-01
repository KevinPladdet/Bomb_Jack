// Template, 2024 IGAD Edition
// Get the latest version from: https://github.com/jbikker/tmpl8
// IGAD/NHTV/BUAS/UU - Jacco Bikker - 2006-2024

#include "precomp.h"
#include "game.h"
#include "audiomanager.h"
#include "textmanager.h"
#include "level.h"
#include "player.h"

#ifdef _DEBUG
#include "vld.h"
#endif

void Game::Init()
{
	m_am = new AudioManager();

	m_am->PlaySFX("sfx/bgm_sfx.mp3", 1.0f);

	m_textmanager = new TextManager();

	m_level = new Level(m_am);
	m_level->surface = screen;

	m_player = new Player(m_level, m_am);
	m_player->surface = screen;
	
	screen->Clear(0x000000);
}

void Game::Tick( float deltaTime )
{
	UpdateUI();
	m_level->DrawLevel(m_player, deltaTime);
	m_player->Update(deltaTime);

	constexpr int Enter = 13;
	// When gameOver or wonGame is true and ENTER is pressed: exit game
	if (GetAsyncKeyState(Enter) & 0x0001 && (m_player->gameOver || m_level->wonGame))
	{
		PostQuitMessage(0);
	}
}

void Game::UpdateUI()
{
	screen->Bar(16, 16, 412, 52, 0x000000); // Clear screen where score UI is (better performance than using screen->Clear)
	int2 scorePos = { 16, 16 };
	string scoreText = string("score ") + to_string(m_player->score);
	m_textmanager->DrawText(screen, scorePos, normalTextSize, scoreText);
}

void Game::Shutdown()
{
	delete m_am;
	delete m_textmanager;
	delete m_level;
	delete m_player;

	m_am = nullptr;
	m_textmanager = nullptr;
	m_level = nullptr;
	m_player = nullptr;
}