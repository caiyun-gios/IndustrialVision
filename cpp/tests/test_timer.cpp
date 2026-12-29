
#include <gtest/gtest.h>

#include "vision/Timer.hpp"

#include <thread>
#include <chrono>

using vision::Timer;

TEST(TimerTest, InitiallyStopped)
{
    Timer timer;

    EXPECT_FALSE(timer.isRunning());

    EXPECT_DOUBLE_EQ(
        timer.elapsedMilliseconds(), 0.0
    );
}

TEST(TimerTest, StartAndStop)
{
    Timer timer;

    timer.start();

    EXPECT_TRUE(timer.isRunning());

    std::this_thread::sleep_for(
        std::chrono::milliseconds(30)
    );

    timer.stop();

    EXPECT_FALSE(timer.isRunning());

    EXPECT_GE(timer.elapsedMilliseconds(), 20.0);
}

TEST(TimerTest, AccumulateTime)
{
    Timer timer;

    timer.start();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(20)
    );

    timer.stop();

    double first = timer.elapsedMilliseconds();

    timer.start();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(20)
    );

    timer.stop();

    double second = timer.elapsedMilliseconds();

    EXPECT_GT(first, 0.0);
    EXPECT_GT(second, first);
}

TEST(TimerTest, Reset)
{
    Timer timer;

    timer.start();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(20)
    );

    timer.stop();

    timer.reset();

    EXPECT_DOUBLE_EQ(
        timer.elapsedMilliseconds(), 0.0
    );

    EXPECT_FALSE(timer.isRunning());
}