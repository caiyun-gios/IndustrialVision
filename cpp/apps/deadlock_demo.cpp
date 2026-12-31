
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>

std::mutex mutexA;
std::mutex mutexB;

int sharedData = 0;

void workerA()
{
    for (int i = 0; i < 10000; ++i)
    {
        std::scoped_lock lock(mutexA, mutexB);

        ++sharedData;
    }
}

void workerB()
{
    for (int i = 0; i < 10000; ++i)
    {
        // Reverse the mutex argument order
        std::scoped_lock lock(mutexB, mutexA);

        ++sharedData;
    }
}

int main()
{
    std::cout << "[Main] Starting workers\n";

    std::thread t1(workerA);
    std::thread t2(workerB);

    t1.join();
    t2.join();

    std::cout << "Expected: 20000\n";

    std::cout << "Actual: "
              << sharedData << '\n';

    std::cout << "All workers finished\n";

    return 0;
}