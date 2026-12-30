
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

std::mutex mtx;

int sharedData = 0;

void worker()
{
    std::unique_lock<std::mutex> lock(
        mtx,
        std::defer_lock
    );

    std::cout << "Worker waiting for lock...\n";

    lock.lock();

    std::cout << "Worker acquired lock\n";

    sharedData = 100;

    std::cout << "Worker updated data\n";

    lock.unlock();

    std::cout << "Worker released lock\n";
}

int main()
{
    std::thread t(worker);

    std::this_thread::sleep_for(
        std::chrono::milliseconds(100)
    );

    t.join();

    std::cout << "Shared data: "
              << sharedData << '\n';

    return 0;
}