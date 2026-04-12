#include "Scheduler.h"

// Add a new scheduled event
void Scheduler::Schedule(uint64_t SampleTime, std::function<void()> fn)
{
	M_Events.push_back({ SampleTime, fn });
}

// Process and trigger events whose time has arrived
void Scheduler::Process(uint64_t CurrentSample)
{
	for (size_t i = 0; i < M_Events.size(); )
	{
		if (M_Events[i].TargetSample <= CurrentSample)
		{
			M_Events[i].Callback();
			M_Events[i] = M_Events.back();
			M_Events.pop_back();
		}
		else
		{
			++i;
		}
	}
}
