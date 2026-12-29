
#include <iostream>

#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

int main()
{
    std::cout << "Parent process started\n";

    std::cout << "Parent PID: "
              << getpid() << '\n';

    std::cout << "Parent PPID: "
              << getppid() << '\n';

    pid_t pid = fork();

    if (pid < 0)
    {
        std::cerr << "fork failed\n";
        return 1;
    }

    if (pid == 0)
    {
        // Child process
        std::cout << "\nChild process started\n";

        std::cout << "Child PID: "
                  << getpid() << '\n';

        std::cout << "Child PPID: "
                  << getppid() << '\n';

        std::cout << "Child is working...\n";

        _exit(0);
    }
    else
    {
        // Parent process
        std::cout << "\nParent created child PID: "
                  << pid << '\n';

        int status = 0;

        if (waitpid(pid, &status, 0) == -1)
        {
            std::cerr << "waitpid failed\n";
            return 1;
        }

        if (WIFEXITED(status))
        {
            std::cout << "Child exit code: "
                      << WEXITSTATUS(status) << '\n';
        }

        std::cout << "Parent process finished\n";
    }

    return 0;
}