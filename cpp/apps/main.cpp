
#include <iostream>
#include <memory>
#include <utility>

#include <opencv2/core.hpp>

#include "vision/Frame.hpp"

int main()
{
    std::cout << "Industrial Vision Edge System\n";
    std::cout << "Day 3: Memory Management\n\n";

    cv::Mat source(
        480,
        640,
        CV_8UC3,
        cv::Scalar(0, 255, 0)
    );

    // 1. Construct a Frame
    vision::Frame original(1, source);

    std::cout << "Original Frame ID: "
              << original.id() << '\n';

    // 2. Test deep copy
    vision::Frame copied(original);

    cv::Mat alias = original.image();
    alias.setTo(cv::Scalar(0, 0, 255));

    std::cout << "Original pixel: "
              << original.image().at<cv::Vec3b>(0, 0)
              << '\n';

    std::cout << "Copied pixel: "
              << copied.image().at<cv::Vec3b>(0, 0)
              << '\n';

    // 3. Test move construction
    vision::Frame moved(std::move(copied));

    std::cout << "Moved Frame ID: "
              << moved.id() << '\n';

    std::cout << "Moved Frame Empty: "
              << std::boolalpha
              << moved.empty() << '\n';

    // 4. Test unique_ptr
    auto framePtr =
        std::make_unique<vision::Frame>(3, source);

    auto transferredPtr = std::move(framePtr);

    std::cout << "Original unique_ptr is null: "
              << (framePtr == nullptr) << '\n';

    std::cout << "Transferred Frame ID: "
              << transferredPtr->id() << '\n';

    // 5. Test shared_ptr
    auto sharedFrame =
        std::make_shared<vision::Frame>(4, source);

    {
        auto anotherOwner = sharedFrame;

        std::cout << "Shared count: "
                  << sharedFrame.use_count() << '\n';
    }

    std::cout << "Shared count after scope: "
              << sharedFrame.use_count() << '\n';

    // 6. Test empty image exception
    try
    {
        cv::Mat emptyImage;

        vision::Frame invalidFrame(5, emptyImage);
    }
    catch (const std::invalid_argument& e)
    {
        std::cout << "Expected exception: "
                  << e.what() << '\n';
    }

    std::cout << "\nDay 3 test finished.\n";

    return 0;
}