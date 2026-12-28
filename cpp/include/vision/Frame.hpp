
#pragma once            //防止头文件被重复包含

#include <opencv2/core.hpp>
#include <chrono>
#include <cstdint>
#include <cstddef>

namespace vision        //避免不同模块的命名冲突
{

class Frame             
{
public:                 //对外提供的操作接口
    using Clock = std::chrono::steady_clock;

    Frame(std::uint64_t id,
          const cv::Mat& image,
          Clock::time_point timestamp = Clock::now());

    std::uint64_t id() const;           //固定宽度的64位无符号整数

    const cv::Mat& image() const;       //通过常量引用传递图像

    Clock::time_point timestamp() const;    //保存时间点

    //函数末尾的const，表示成员函数不会修改对象的普通成员
    int width() const;

    int height() const;

    int channels() const;

    std::size_t sizeBytes() const;

    bool empty() const;

private:            //类内部保存的数据
    std::uint64_t id_;
    cv::Mat image_;
    Clock::time_point timestamp_;
};

} // namespace vision