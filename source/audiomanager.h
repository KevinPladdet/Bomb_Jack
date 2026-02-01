#pragma once

class ma_engine;

class AudioManager
{
public:
	AudioManager();
	~AudioManager();
	void PlaySFX(char* sfxName, float volume);

private:
	ma_engine* engine = nullptr;
};