
#include <iostream>
#include <thread>
#include <chrono>

#include "vision/Timer.hpp"

void task(int id)
{
    std::this_thread::sleep_for(
        std::chrono::seconds(2)
    );

    std::cout << "Task "
              << id << " finished\n";
}

int main()
{
    vision::Timer timer;

    // Sequential execution
    std::cout << "Sequential execution:\n";

    timer.start();

    task(1);
    task(2);
    task(3);

    timer.stop();

    std::cout << "Sequential time: "
              << timer.elapsedSeconds()
              << " seconds\n\n";

    timer.reset();

    // Concurrent execution
    std::cout << "Concurrent execution:\n";

    timer.start();

    std::thread t1(task, 1);
    std::thread t2(task, 2);
    std::thread t3(task, 3);

    t1.join();
    t2.join();
    t3.join();

    timer.stop();

    std::cout << "Concurrent time: "
              << timer.elapsedSeconds()
              << " seconds\n";

    return 0;
}