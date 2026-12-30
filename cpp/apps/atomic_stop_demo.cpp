
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>

std::atomic<bool> running{true};//定义全局原子变量

void worker()
{
    int frameId = 0;

    std::cout << "[Worker] Started\n";

    while (running.load())
    {
        std::cout << "[Worker] Processing frame "
                  << ++frameId << '\n';

        std::this_thread::sleep_for(
            std::chrono::milliseconds(500)
        );
    }

    std::cout << "[Worker] Releasing resources\n";
    std::cout << "[Worker] Stopped\n";
}

int main()
{
    std::thread workerThread(worker);

    std::this_thread::sleep_for(
        std::chrono::seconds(3)
    );

    running.store(false);

    workerThread.join();

    std::cout << "[Main] System shutdown completed\n";

    return 0;
}