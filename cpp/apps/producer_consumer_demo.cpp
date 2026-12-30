
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>

std::queue<int> taskQueue;

std::mutex queueMutex;
std::mutex outputMutex;

std::condition_variable cv;

bool finished = false;

void producer()
{
    for (int i = 1; i <= 10; ++i)
    {
        // Simulate camera capture
        std::this_thread::sleep_for(
            std::chrono::milliseconds(200)
        );

        {
            std::lock_guard<std::mutex> lock(
                queueMutex
            );

            taskQueue.push(i);
        }

        {
            std::lock_guard<std::mutex> lock(
                outputMutex
            );

            std::cout << "[Producer] Produced: "
                      << i << '\n';
        }

        cv.notify_one();
    }

    // No more tasks will be produced
    {
        std::lock_guard<std::mutex> lock(
            queueMutex
        );

        finished = true;
    }

    cv.notify_all();
}

void consumer(int id, int& processedCount)
{
    while (true)
    {
        int task = 0;

        {
            std::unique_lock<std::mutex> lock(
                queueMutex
            );

            cv.wait(lock, [] {
                return !taskQueue.empty()
                       || finished;
            });

            if (taskQueue.empty() && finished)
            {
                break;
            }

            task = taskQueue.front();

            taskQueue.pop();
        }

        // Process outside the queue lock
        std::this_thread::sleep_for(
            std::chrono::milliseconds(500)
        );

        ++processedCount;

        {
            std::lock_guard<std::mutex> lock(
                outputMutex
            );

            std::cout << "[Consumer " << id
                      << "] Processed: "
                      << task << '\n';
        }
    }
}

int main()
{
    int processedCount = 0;

    std::thread consumerThread(
        consumer, 1, std::ref(processedCount)
    );

    std::thread producerThread(producer);

    producerThread.join();
    consumerThread.join();

    std::cout << "Total processed: "
              << processedCount << '\n';

    std::cout << "All tasks completed\n";

    return 0;
}