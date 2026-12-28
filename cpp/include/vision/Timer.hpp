
#pragma once

#include <chrono>

namespace vision
{

class Timer
{
public:
    using Clock = std::chrono::steady_clock;

    Timer() = default;

    void start();

    void stop();

    void reset();

    double elapsedMilliseconds() const;

    double elapsedSeconds() const;

    bool isRunning() const;

private:
    Clock::time_point startTime_{};

    Clock::duration accumulatedTime_{};

    bool running_{false};
};

} // namespace vision