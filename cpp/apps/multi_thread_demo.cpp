
#include <iostream>
#include <thread>
#include <chrono>

void worker(int id, int taskCount)
{
    std::cout << "[Worker " << id
              << "] Started\n";

    for (int i = 1; i <= taskCount; ++i)
    {
        std::cout << "[Worker " << id
                  << "] Task " << i << '\n';

        std::this_thread::sleep_for(
            std::chrono::milliseconds(300)
        );
    }

    std::cout << "[Worker " << id
              << "] Finished\n";
}

int main()
{
    std::cout << "[Main] Starting workers\n";

    std::thread t1(worker, 1, 5);
    std::thread t2(worker, 2, 5);
    std::thread t3(worker, 3, 5);

    std::cout << "[Main] All workers created\n";

    t1.join();
    t2.join();
    t3.join();

    std::cout << "[Main] All workers finished\n";

    return 0;
}