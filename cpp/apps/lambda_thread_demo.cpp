
#include <iostream>
#include <thread>
#include <string>

int main()
{
    int cameraId = 0;

    std::string cameraName = "USB Camera";

    std::thread cameraThread(
        [cameraId, cameraName]()
        {
            std::cout << "Camera ID: "
                      << cameraId << '\n';

            std::cout << "Camera Name: "
                      << cameraName << '\n';

            std::cout << "Camera thread started\n";
        }
    );

    cameraThread.join();

    std::cout << "Main thread finished\n";

    return 0;
}