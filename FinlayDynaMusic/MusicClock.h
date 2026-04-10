#pragma once

//Apparently this header is good for optimising by specifying the size of ints being used so they use less memory
#include <cstdint>

struct MusicalTime
{
	int Bar = 0;
	int Beat = 0;
	double BeatFraction = 0.0; // 0 - 1 Not on beat to perfectly on beat
};

class MusicClock
{
public:
	MusicClock(double SampleRate = 48000.0);

	void SetBPM(double BPM);
	void SetTimeSignature(int BeatsPerBar);

	void Advance(uint32_t Frames);

	uint64_t GetCurrentSample() const;

	double GetBPM() const;
	int GetBeatsPerBar() const;

	double GetSamplesPerBeat() const;
	double GetSamplesPerBar() const;

	MusicalTime GetMusicalTime() const;

	uint64_t GetNextBeatSample() const;
	uint64_t GetNextBarSample() const;

private: 
	double M_SampleRate;
	double M_BPM;
	int M_BeatsPerBar;

	uint64_t M_CurrentSample;
};