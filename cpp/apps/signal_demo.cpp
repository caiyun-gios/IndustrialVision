
#include <iostream>
#include <csignal>
#include <thread>
#include <chrono>

#include <unistd.h>

namespace
{

volatile std::sig_atomic_t running = 1;

void handleSignal(int signal)
{
    // Only perform an atomic signal-safe assignment here.
    if (signal == SIGINT || signal == SIGTERM)
    {
        running = 0;
    }
}

}

int main()
{
    struct sigaction action{};

    action.sa_handler = handleSignal;

    sigemptyset(&action.sa_mask);

    action.sa_flags = 0;

    if (sigaction(SIGINT, &action, nullptr) == -1)
    {
        std::cerr << "Failed to register SIGINT\n";
        return 1;
    }

    if (sigaction(SIGTERM, &action, nullptr) == -1)
    {
        std::cerr << "Failed to register SIGTERM\n";
        return 1;
    }

    std::cout << "Industrial Vision Edge System\n";
    std::cout << "Day 7: Signal Handling Demo\n";

    std::cout << "Process PID: "
              << getpid() << '\n';

    std::cout << "Waiting for signals...\n";

    int counter = 0;

    while (running)
    {
        std::cout << "System running: "
                  << ++counter << '\n';

        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }

    std::cout << "\nTermination signal received.\n";

    std::cout << "Releasing resources...\n";

    // Simulate resource cleanup
    std::this_thread::sleep_for(
        std::chrono::milliseconds(500)
    );

    std::cout << "System shutdown completed.\n";

    return 0;
}