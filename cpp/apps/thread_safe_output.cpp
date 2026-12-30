
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <chrono>

std::mutex outputMutex;

void worker(int id)
{
    for (int i = 1; i <= 5; ++i)
    {
        {
            std::lock_guard<std::mutex> lock(
                outputMutex
            );

            std::cout << "[Worker "
                      << id << "] Task "
                      << i << '\n';
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(100)
        );
    }
}

int main()
{
    std::vector<std::thread> threads;

    for (int i = 1; i <= 3; ++i)
    {
        threads.emplace_back(worker, i);
    }

    for (auto& t : threads)
    {
        t.join();
    }

    std::cout << "All workers finished\n";

    return 0;
}