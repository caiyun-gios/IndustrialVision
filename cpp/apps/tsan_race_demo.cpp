
#include <iostream>
#include <thread>
#include <vector>

int counter = 0;

void worker()
{
    for (int i = 0; i < 100000; ++i)
    {
        // Intentional data race for TSan testing
        counter++;
    }
}

int main()
{
    std::vector<std::thread> threads;

    for (int i = 0; i < 4; ++i)
    {
        threads.emplace_back(worker);
    }

    for (auto& t : threads)
    {
        t.join();
    }

    std::cout << "Counter: "
              << counter << '\n';

    return 0;
}