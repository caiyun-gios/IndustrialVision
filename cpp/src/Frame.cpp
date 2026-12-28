
#include "vision/Frame.hpp"

#include <stdexcept>
#include <utility>

namespace vision
{

Frame::Frame(std::uint64_t id,
             const cv::Mat& image,
             Clock::time_point timestamp)
    : id_(id),
      image_(image.clone()),
      timestamp_(timestamp)
{
    if (image.empty())
    {
        throw std::invalid_argument(
            "Frame cannot contain an empty image"
        );
    }
}

Frame::Frame(const Frame& other)
    : id_(other.id_),
      image_(other.image_.clone()),
      timestamp_(other.timestamp_)
{
}

Frame& Frame::operator=(const Frame& other)
{
    if (this != &other)
    {
        // Clone first to provide strong exception safety
        cv::Mat copiedImage = other.image_.clone();

        id_ = other.id_;
        image_ = std::move(copiedImage);
        timestamp_ = other.timestamp_;
    }

    return *this;
}

std::uint64_t Frame::id() const
{
    return id_;
}

const cv::Mat& Frame::image() const
{
    return image_;
}

Frame::Clock::time_point Frame::timestamp() const
{
    return timestamp_;
}

int Frame::width() const
{
    return image_.cols;
}

int Frame::height() const
{
    return image_.rows;
}

int Frame::channels() const
{
    return image_.channels();
}

std::size_t Frame::sizeBytes() const
{
    return image_.total() * image_.elemSize();
}

bool Frame::empty() const
{
    return image_.empty();
}

} // namespace vision