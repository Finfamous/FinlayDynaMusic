#include <cstdint>
#include <functional>
#include <vector>

struct ScheduledEvent
{
	uint64_t TargetSample; //When to trigger Event
	std::function<void()> Callback;
};

class Scheduler
{
public:
	void Schedule(uint64_t SampleTime, std::function<void()> fn);
	void Process(uint64_t CurrentSample);
private:
	std::vector<ScheduledEvent> M_Events;
};