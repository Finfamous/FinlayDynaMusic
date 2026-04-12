#include "MusicClock.h"
#include <cmath>

//Set up all the logic
MusicClock::MusicClock(double SampleRate) : M_SampleRate(SampleRate), M_BPM(120.0), M_BeatsPerBar(4), M_CurrentSample(0)
{
}

void MusicClock::SetBPM(double BPM)
{
	M_BPM = BPM;
}

void MusicClock::SetTimeSignature(int BeatsPerBar) 
{
	M_BeatsPerBar = BeatsPerBar;
}

void MusicClock::Advance(uint32_t Frames)
{
	M_CurrentSample += Frames;
}

uint64_t MusicClock::GetCurrentSample() const
{
	return M_CurrentSample;
}

double MusicClock::GetBPM() const
{
	return M_BPM;
}

int MusicClock::GetBeatsPerBar() const
{
	return M_BeatsPerBar;
}

double MusicClock::GetSamplesPerBeat() const
{
	return (60.0 / M_BPM) * M_SampleRate;
}

double MusicClock::GetSamplesPerBar() const
{
	return GetSamplesPerBar() * M_BeatsPerBar;
}

//Convert musical time into frames / samplerate
MusicalTime MusicClock::GetMusicalTime() const
{
	MusicalTime MT;

	double SamplesPerBeat = GetSamplesPerBeat(); 
	double TotalBeats = M_CurrentSample / SamplesPerBeat; // Total number of beats elapsed since start

	int WholeBeats = static_cast<int>(TotalBeats);
	MT.BeatFraction = TotalBeats - WholeBeats; // Fractional progress within current beat (0.0 → 1.0)

	MT.Bar = WholeBeats / M_BeatsPerBar;  // Calculate current bar (integer division)
	MT.Beat = WholeBeats % M_BeatsPerBar; // Calculate current beat within the bar

	return MT;
}

//Quantisation
uint64_t MusicClock::GetNextBeatSample() const
{
	double SPB = GetSamplesPerBeat();
	double NextBeat = std::ceil(M_CurrentSample / SPB);  // Find next whole beat index (ceil ensures we go forward)
	return static_cast<uint64_t>(NextBeat * SPB);    // Convert beat index back to sample position
}

uint64_t MusicClock::GetNextBarSample() const
{
	double SamplesPerBar = GetSamplesPerBar();
	double NextBar = std::ceil(M_CurrentSample / SamplesPerBar);  // Find next whole bar index
	return static_cast<uint64_t>(NextBar * SamplesPerBar); // Convert bar index back to sample position
}
