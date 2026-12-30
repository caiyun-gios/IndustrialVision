
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>

std::atomic<int> counter{0};

void worker(int iterations)
{
    for (int i = 0; i < iterations; ++i)
    {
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

    std::cout << "Expected: "
              << THREAD_COUNT * ITERATIONS
              << '\n';

    std::cout << "Actual: "
              << counter.load()
              << '\n';

    std::cout << std::boolalpha;

    std::cout << "Is lock-free: "
              << counter.is_lock_free()
              << '\n';

    return 0;
}