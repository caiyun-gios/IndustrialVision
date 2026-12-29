
#include <iostream>
#include <thread>
#include <chrono>

void worker()
{
    std::cout << "[Worker] Thread started\n";

    for (int i = 1; i <= 5; ++i)
    {
        std::cout << "[Worker] Processing: "
                  << i << '\n';

        std::this_thread::sleep_for(
            std::chrono::milliseconds(500)
        );
    }

    std::cout << "[Worker] Thread finished\n";
}

int main()
{
    std::cout << "[Main] Main thread started\n";

    // Create a new thread
    std::thread t(worker);

    std::cout << "[Main] Worker thread created\n";

    // Wait for worker to finish
    t.join();

    std::cout << "[Main] Worker joined\n";

    std::cout << "[Main] Main thread finished\n";

    return 0;
}