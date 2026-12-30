
#include <iostream>
#include <thread>
#include <chrono>

#include "vision/BoundedQueue.hpp"

void testEmptyQueue()
{
    vision::BoundedQueue<int> queue(3);

    bool stopped = false;

    std::thread consumer([&] {
        std::cout << "[Consumer] Waiting for data\n";

        auto item = queue.pop();

        stopped = !item.has_value();

        std::cout << "[Consumer] Exited\n";
    });

    std::this_thread::sleep_for(
        std::chrono::seconds(1)
    );

    queue.close();

    consumer.join();

    std::cout << "Empty queue shutdown: "
              << (stopped ? "PASS" : "FAIL")
              << "\n\n";
}

void testFullQueue()
{
    vision::BoundedQueue<int> queue(1);

    queue.push(100);

    bool rejected = false;

    std::thread producer([&] {
        std::cout << "[Producer] Waiting for space\n";

        rejected = !queue.push(200);

        std::cout << "[Producer] Exited\n";
    });

    std::this_thread::sleep_for(
        std::chrono::seconds(1)
    );

    queue.close();

    producer.join();

    auto remaining = queue.pop();

    auto empty = queue.pop();

    bool passed = rejected
                  && remaining.has_value()
                  && *remaining == 100
                  && !empty.has_value();

    std::cout << "Full queue shutdown: "
              << (passed ? "PASS" : "FAIL")
              << '\n';
}

int main()
{
    testEmptyQueue();

    testFullQueue();

    std::cout << "\nAll shutdown tests completed\n";

    return 0;
}