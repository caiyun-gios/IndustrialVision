
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <atomic>
#include <chrono>

#include "vision/BoundedQueue.hpp"

constexpr int PRODUCER_COUNT = 4;
constexpr int CONSUMER_COUNT = 4;
constexpr int TASKS_PER_PRODUCER = 25000;

constexpr int TOTAL_TASKS =
    PRODUCER_COUNT * TASKS_PER_PRODUCER;

vision::BoundedQueue<int> queue(64);

std::vector<int> seen(TOTAL_TASKS, 0);

std::mutex seenMutex;

std::atomic<int> processed{0};

void producer(int id)
{
    int base = id * TASKS_PER_PRODUCER;

    for (int i = 0; i < TASKS_PER_PRODUCER; ++i)
    {
        int taskId = base + i;

        if (!queue.push(taskId))
        {
            return;
        }
    }
}

void consumer()
{
    while (auto item = queue.pop())
    {
        {
            std::lock_guard<std::mutex> lock(
                seenMutex
            );

            ++seen[*item];
        }

        processed.fetch_add(1);
    }
}

int main()
{
    auto start = std::chrono::steady_clock::now();

    std::vector<std::thread> producers;
    std::vector<std::thread> consumers;

    for (int i = 0; i < CONSUMER_COUNT; ++i)
    {
        consumers.emplace_back(consumer);
    }

    for (int i = 0; i < PRODUCER_COUNT; ++i)
    {
        producers.emplace_back(producer, i);
    }

    for (auto& t : producers)
    {
        t.join();
    }

    queue.close();

    for (auto& t : consumers)
    {
        t.join();
    }

    auto end = std::chrono::steady_clock::now();

    double elapsed =
        std::chrono::duration<double>(end - start).count();

    int missing = 0;
    int duplicated = 0;

    for (int count : seen)
    {
        if (count == 0)
        {
            ++missing;
        }
        else if (count > 1)
        {
            ++duplicated;
        }
    }

    double throughput =
        processed.load() / elapsed;

    std::cout << "\n========== Stress Test ==========\n";

    std::cout << "Expected tasks: "
              << TOTAL_TASKS << '\n';

    std::cout << "Processed tasks: "
              << processed.load() << '\n';

    std::cout << "Missing tasks: "
              << missing << '\n';

    std::cout << "Duplicated tasks: "
              << duplicated << '\n';

    std::cout << "Final queue size: "
              << queue.size() << '\n';

    std::cout << "Elapsed time: "
              << elapsed << " seconds\n";

    std::cout << "Throughput: "
              << throughput << " tasks/s\n";

    bool passed =
        processed.load() == TOTAL_TASKS &&
        missing == 0 &&
        duplicated == 0 &&
        queue.size() == 0 &&
        queue.isClosed();

    std::cout << "Stress test: "
              << (passed ? "PASS" : "FAIL")
              << '\n';

    return passed ? 0 : 1;
}