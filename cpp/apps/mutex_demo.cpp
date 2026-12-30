
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

int counter = 0;

std::mutex counterMutex;

void worker(int iterations)
{
    for (int i = 0; i < iterations; ++i)
    {
        std::lock_guard<std::mutex> lock(
            counterMutex
        );

        counter++;
    }
}

int main()
{
    constexpr int THREAD_COUNT = 4;
    constexpr int ITERATIONS = 100000;

    std::vector<std::thread> threads;

    for (int i = 0; i < THREAD_COUNT; ++i)
    {
        threads.emplace_back(
            worker,
            ITERATIONS
        );
    }

    for (auto& t : threads)
    {
        t.join();
    }

    const int expected =
        THREAD_COUNT * ITERATIONS;

    std::cout << "Expected: "
              << expected << '\n';

    std::cout << "Actual: "
              << counter << '\n';

    return 0;
}