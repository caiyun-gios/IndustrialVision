
#pragma once

#include <opencv2/core.hpp>

#include <chrono>
#include <cstdint>
#include <cstddef>

namespace vision
{

class Frame
{
public:
    using Clock = std::chrono::steady_clock;

    // Constructor
    Frame(std::uint64_t id,
          const cv::Mat& image,
          Clock::time_point timestamp = Clock::now());

    // Copy constructor
    Frame(const Frame& other);

    // Copy assignment
    Frame& operator=(const Frame& other);

    // Move constructor
    Frame(Frame&& other) noexcept = default;

    // Move assignment
    Frame& operator=(Frame&& other) noexcept = default;

    // Destructor
    ~Frame() = default;

    std::uint64_t id() const;

    const cv::Mat& image() const;

    Clock::time_point timestamp() const;

    int width() const;

    int height() const;

    int channels() const;

    std::size_t sizeBytes() const;

    bool empty() const;

private:
    std::uint64_t id_;
    cv::Mat image_;
    Clock::time_point timestamp_;
};

} // namespace vision