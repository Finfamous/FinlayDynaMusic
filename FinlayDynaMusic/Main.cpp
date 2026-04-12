#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <iostream>
#include "MusicClock.h"
#include "Scheduler.h"



MusicClock MyClock;
Scheduler MyScheduler;

void Data_Callback(ma_device* device, void* output, const void* input, ma_uint32 FrameCount)
{
	auto* Clock = static_cast<MusicClock*>(device->pUserData);

	static uint64_t nextBeatSample = 0;

	uint64_t currentSample = Clock->GetCurrentSample();

	// First-time setup
	if (nextBeatSample == 0)
		nextBeatSample = Clock->GetNextBeatSample();

	//Advance time
	Clock->Advance(FrameCount);
	MyScheduler.Process(Clock->GetCurrentSample());

	uint64_t newSample = Clock->GetCurrentSample();

	// Check if we crossed a beat boundary
	if (currentSample < nextBeatSample && newSample >= nextBeatSample)
	{
		auto mt = Clock->GetMusicalTime();

		printf("Beat! Bar: %d Beat: %d\n", mt.Bar, mt.Beat);

		// Schedule next beat
		nextBeatSample = Clock->GetNextBeatSample();
	}
}

int main() 
{
	ma_device_config Config = ma_device_config_init(ma_device_type_playback);

	Config.dataCallback = Data_Callback;
	Config.pUserData = &MyClock;

	ma_device Device;
	if (ma_device_init(NULL, &Config, &Device) != MA_SUCCESS) 
	{
		std::cout << "Failed to init audio\n";
		return -1;
	}

	//Test the beat event scheduler
	uint64_t nextBeat = MyClock.GetNextBeatSample();

	MyScheduler.Schedule(nextBeat, []() {
		printf("Scheduled Beat Triggered!\n");
		});

	ma_device_start(&Device);

	std::cout << "Running";
	std::cin.get();

	ma_device_uninit(&Device);

	return 0;
}