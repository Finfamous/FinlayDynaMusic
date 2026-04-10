#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <iostream>

int main() 
{
	ma_engine AudioEngine;

	if (ma_engine_init(NULL, &AudioEngine) != MA_SUCCESS) 
	{
		std::cout << "Failed to init audio\n";
		return -1;
	}

	ma_engine_play_sound(&AudioEngine, "ItsAllConnected.wav", NULL);

	std::cout << "Playing MUSIC!";
	std::cin.get();

	ma_engine_uninit(&AudioEngine);
	return 0;
}