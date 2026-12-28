
#include <iostream>
#include <thread>
#include <opencv2/core.hpp>

int main()
{
    std::cout << "================================\n";
    std::cout << " Industrial Vision Edge System\n";
    std::cout << " Version: 0.1.0\n";
    std::cout << "================================\n";

    // C++ standard
    std::cout << "C++ Standard: "
              << __cplusplus << '\n';   //__cplusplus:C++标准版本宏

    // CPU concurrency
    std::cout << "Hardware concurrency: "
              << std::thread::hardware_concurrency()
              << '\n';

    // OpenCV version
    std::cout << "OpenCV Version: "
              << CV_VERSION << '\n';

    // Create a test image
    cv::Mat image(          //cv::Mat：OpenCV图像数据结构
        480,
        640,
        CV_8UC3,            //8位无符号三通道图像
        cv::Scalar(0, 255, 0)//cv::Scalar：像素初始化
    );

    std::cout << "Image width: "
              << image.cols << '\n';

    std::cout << "Image height: "
              << image.rows << '\n';

    std::cout << "Image channels: "
              << image.channels() << '\n';

    std::cout << "Image memory: "
              << image.total() * image.elemSize()   //image.total()：像素元素数量；image.elemSize()：每个像素元素的字节大小
              << " bytes\n";

    std::cout << "System initialized successfully.\n";

    return 0;
}