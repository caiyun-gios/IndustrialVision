
#include <gtest/gtest.h>

#include "vision/Frame.hpp"

#include <opencv2/core.hpp>
#include <stdexcept>

using vision::Frame;

TEST(FrameTest, CreateFrame)
{
    cv::Mat image(
        480, 640, CV_8UC3,
        cv::Scalar(0, 255, 0)
    );

    Frame frame(1, image);

    EXPECT_EQ(frame.id(), 1);
    EXPECT_EQ(frame.width(), 640);
    EXPECT_EQ(frame.height(), 480);
    EXPECT_EQ(frame.channels(), 3);

    EXPECT_EQ(frame.sizeBytes(), 921600);

    EXPECT_FALSE(frame.empty());
}

TEST(FrameTest, DeepCopy)
{
    cv::Mat image(
        100, 100, CV_8UC3,
        cv::Scalar(0, 255, 0)
    );

    Frame original(1, image);

    Frame copied(original);

    image.setTo(cv::Scalar(0, 0, 255));

    EXPECT_EQ(
        original.image().at<cv::Vec3b>(0, 0),
        cv::Vec3b(0, 255, 0)
    );

    EXPECT_EQ(
        copied.image().at<cv::Vec3b>(0, 0),
        cv::Vec3b(0, 255, 0)
    );
}

TEST(FrameTest, MoveConstruction)
{
    cv::Mat image(
        100, 100, CV_8UC3,
        cv::Scalar(0, 255, 0)
    );

    Frame original(2, image);

    Frame moved(std::move(original));

    EXPECT_EQ(moved.id(), 2);
    EXPECT_FALSE(moved.empty());
}

TEST(FrameTest, EmptyImageThrows)
{
    cv::Mat image;

    EXPECT_THROW(
        Frame frame(3, image),
        std::invalid_argument
    );
}