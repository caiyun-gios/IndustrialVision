
#include <iostream>
#include <thread>
#include <chrono>

#include "vision/Timer.hpp"

int main()
{
    std::cout << "Industrial Vision Edge System\n";
    std::cout << "Day 4: Timer Module Test\n\n";

    vision::Timer timer;

    // Test 1: Basic timing
    timer.start();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(200)
    );

    timer.stop();

    std::cout << "Test 1: "
              << timer.elapsedMilliseconds()
              << " ms\n";

    // Test 2: Accumulated timing
    timer.start();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(100)
    );

    timer.stop();

    std::cout << "Test 2: "
              << timer.elapsedMilliseconds()
              << " ms\n";

    // Test 3: Reset
    timer.reset();

    std::cout << "After reset: "
              << timer.elapsedMilliseconds()
              << " ms\n";

    // Test 4: Restart
    timer.start();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(150)
    );

    timer.stop();

    std::cout << "After restart: "
              << timer.elapsedMilliseconds()
              << " ms\n";

    std::cout << "\nTimer test finished.\n";

    return 0;
}