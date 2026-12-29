
#include <iostream>
#include <cstring>

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <cerrno>

int main()
{
    const char* filename = "build/day6_test.txt";

    // Open or create a file
    int fd = open(
        filename,
        O_CREAT | O_RDWR | O_TRUNC,
        0644
    );

    if (fd == -1)
    {
        std::cerr << "open failed: "
                  << strerror(errno) << '\n';
        return 1;
    }

    std::cout << "File descriptor: "
              << fd << '\n';

    // Write data
    const char* message =
        "Industrial Vision Edge System\n"
        "Linux File Descriptor Test\n";

    const std::size_t length = strlen(message);

    std::size_t written = 0;

    while (written < length)
    {
        ssize_t n = write(
            fd,
            message + written,
            length - written
        );

        if (n == -1)
        {
            if (errno == EINTR)
                continue;

            std::cerr << "write failed: "
                      << strerror(errno) << '\n';

            close(fd);
            return 1;
        }

        if (n == 0)
        {
            std::cerr << "write returned zero\n";
            close(fd);
            return 1;
        }

        written += static_cast<std::size_t>(n);
    }

    std::cout << "Write bytes: "
              << written << '\n';

    // Move file offset to beginning
    if (lseek(fd, 0, SEEK_SET) == -1)
    {
        std::cerr << "lseek failed\n";
        close(fd);
        return 1;
    }

    // Read data
    char buffer[256]{};

    ssize_t bytesRead = read(
        fd,
        buffer,
        sizeof(buffer) - 1
    );

    if (bytesRead == -1)
    {
        std::cerr << "read failed: "
                  << strerror(errno) << '\n';

        close(fd);
        return 1;
    }

    buffer[bytesRead] = '\0';

    std::cout << "\nRead content:\n";
    std::cout << buffer;

    // Get file information
    struct stat fileInfo{};

    if (fstat(fd, &fileInfo) == -1)
    {
        std::cerr << "fstat failed\n";
        close(fd);
        return 1;
    }

    std::cout << "\nFile size: "
              << fileInfo.st_size << " bytes\n";

    // Close file
    if (close(fd) == -1)
    {
        std::cerr << "close failed\n";
        return 1;
    }

    std::cout << "File closed successfully.\n";

    return 0;
}