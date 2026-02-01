#include "precomp.h"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "audiomanager.h"

AudioManager::AudioManager()
{
	engine = new ma_engine;
	ma_engine_init(NULL, engine);
}

AudioManager::~AudioManager()
{
	ma_engine_uninit(engine);
	delete engine;
	engine = nullptr;
}

void AudioManager::PlaySFX(char* sfxName, float volume)
{
	ma_engine_set_volume(engine, volume); // goes from 0.0 (silent) to 1.0 (full volume)
	ma_engine_play_sound(engine, sfxName, NULL);
}