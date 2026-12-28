
#include <iostream>
#include <opencv2/core.hpp>

#include "vision/Frame.hpp"

int main()
{
    std::cout << "Industrial Vision Edge System\n";
    std::cout << "Frame module test\n\n";

    cv::Mat image(
        480,
        640,
        CV_8UC3,
        cv::Scalar(0, 255, 0)
    );

    vision::Frame frame(1, image);

    std::cout << "Frame ID: "
              << frame.id() << '\n';

    std::cout << "Width: "
              << frame.width() << '\n';

    std::cout << "Height: "
              << frame.height() << '\n';

    std::cout << "Channels: "
              << frame.channels() << '\n';

    std::cout << "Image bytes: "
              << frame.sizeBytes() << '\n';

    std::cout << "Empty: "
              << std::boolalpha
              << frame.empty() << '\n';

    // Modify the original image
    image.setTo(cv::Scalar(0, 0, 255));

    const auto original_pixel =
        image.at<cv::Vec3b>(0, 0);

    const auto frame_pixel =
        frame.image().at<cv::Vec3b>(0, 0);

    std::cout << "Original pixel: "
              << original_pixel << '\n';

    std::cout << "Frame pixel: "
              << frame_pixel << '\n';

    return 0;
}