
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

std::mutex mtx;
std::condition_variable cv;

bool ready = false;
int sharedData = 0;

void worker()
{
    std::unique_lock<std::mutex> lock(mtx);

    std::cout << "[Worker] Waiting for data...\n";

    cv.wait(lock, [] {
        return ready;
    });

    std::cout << "[Worker] Received data: "
              << sharedData << '\n';

    std::cout << "[Worker] Task completed\n";
}

int main()
{
    std::thread t(worker);

    // Simulate data preparation
    std::this_thread::sleep_for(
        std::chrono::seconds(3)
    );

    {
        std::lock_guard<std::mutex> lock(mtx);

        sharedData = 100;
        ready = true;

        std::cout << "[Main] Data is ready\n";
    }

    // Wake up the worker
    cv.notify_one();

    t.join();

    std::cout << "[Main] Program finished\n";

    return 0;
}