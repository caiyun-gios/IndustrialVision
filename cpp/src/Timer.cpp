
#include "vision/Timer.hpp"

namespace vision
{

void Timer::start()
{
    if (!running_)
    {
        startTime_ = Clock::now();
        running_ = true;
    }
}

void Timer::stop()
{
    if (running_)
    {
        accumulatedTime_ += Clock::now() - startTime_;
        running_ = false;
    }
}

void Timer::reset()
{
    accumulatedTime_ = Clock::duration::zero();

    if (running_)
    {
        startTime_ = Clock::now();
    }
}

double Timer::elapsedMilliseconds() const
{
    auto elapsed = accumulatedTime_;

    if (running_)
    {
        elapsed += Clock::now() - startTime_;
    }

    return std::chrono::duration<double, std::milli>(
        elapsed
    ).count();
}

double Timer::elapsedSeconds() const
{
    return elapsedMilliseconds() / 1000.0;
}

bool Timer::isRunning() const
{
    return running_;
}

} // namespace vision