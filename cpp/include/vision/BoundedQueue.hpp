
#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <utility>
#include <stdexcept>
#include <cstddef>

namespace vision
{

template<typename T>
class BoundedQueue
{
public:

    explicit BoundedQueue(std::size_t capacity)
        : capacity_(capacity)
    {
        if (capacity_ == 0)
        {
            throw std::invalid_argument(
                "Queue capacity must be greater than zero"
            );
        }
    }

    BoundedQueue(const BoundedQueue&) = delete;

    BoundedQueue& operator=(
        const BoundedQueue&
    ) = delete;

    // Push an item into the queue.
    // Return false if the queue is closed.
    bool push(T item)
    {
        std::unique_lock<std::mutex> lock(mutex_);

        notFull_.wait(lock, [this] {
            return queue_.size() < capacity_
                   || closed_;
        });

        if (closed_)
        {
            return false;
        }

        queue_.push(std::move(item));

        lock.unlock();

        notEmpty_.notify_one();

        return true;
    }

    // Pop an item from the queue.
    // Return nullopt if closed and empty.
    std::optional<T> pop()
    {
        std::unique_lock<std::mutex> lock(mutex_);

        notEmpty_.wait(lock, [this] {
            return !queue_.empty()
                   || closed_;
        });

        if (queue_.empty())
        {
            return std::nullopt;
        }

        std::optional<T> item(
            std::in_place,
            std::move(queue_.front())
        );

        queue_.pop();

        lock.unlock();

        notFull_.notify_one();

        return item;
    }

    // Close the queue and wake all waiting threads.
    void close()
    {
        {
            std::lock_guard<std::mutex> lock(mutex_);

            closed_ = true;
        }

        notEmpty_.notify_all();
        notFull_.notify_all();
    }

    std::size_t size() const
    {
        std::lock_guard<std::mutex> lock(mutex_);

        return queue_.size();
    }

    std::size_t capacity() const noexcept
    {
        return capacity_;
    }

    bool isClosed() const
    {
        std::lock_guard<std::mutex> lock(mutex_);

        return closed_;
    }

private:

    std::queue<T> queue_;

    const std::size_t capacity_;

    mutable std::mutex mutex_;

    std::condition_variable notEmpty_;
    std::condition_variable notFull_;

    bool closed_ = false;
};

}