
#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>

#include "vision/BoundedQueue.hpp"

vision::BoundedQueue<int> queue(3);

std::mutex outputMutex;

void producer()
{
    for (int i = 1; i <= 10; ++i)
    {
        {
            std::lock_guard<std::mutex> lock(
                outputMutex
            );

            std::cout << "[Producer] Trying to push: "
                      << i << '\n';
        }

        if (!queue.push(i))
        {
            break;
        }

        {
            std::lock_guard<std::mutex> lock(
                outputMutex
            );

            std::cout << "[Producer] Pushed: "
                      << i
                      << " | Queue size: "
                      << queue.size()
                      << '\n';
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(100)
        );
    }

    queue.close();
}

void consumer()
{
    int processed = 0;

    while (auto item = queue.pop())
    {
        {
            std::lock_guard<std::mutex> lock(
                outputMutex
            );

            std::cout << "[Consumer] Processing: "
                      << *item << '\n';
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(500)
        );

        ++processed;
    }

    std::cout << "[Consumer] Total processed: "
              << processed << '\n';
}

int main()
{
    std::cout << "Queue capacity: "
              << queue.capacity() << '\n';

    std::thread producerThread(producer);

    std::thread consumerThread(consumer);

    producerThread.join();

    consumerThread.join();

    std::cout << "Final queue size: "
              << queue.size() << '\n';

    std::cout << "Queue closed: "
              << std::boolalpha
              << queue.isClosed() << '\n';

    std::cout << "All threads finished\n";

    return 0;
}