#pragma once
#include <atomic>
#include <vector>
#include <cstddef>
#include <memory>

namespace aq
{

    template <typename T, size_t Capacity>
    class AtomicQueue
    {
        static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be a power of 2");

    public:
        AtomicQueue() : head_(0), tail_(0)
        {
            ring_ = std::make_unique<T[]>(Capacity);
        }

        AtomicQueue(const AtomicQueue &) = delete;
        AtomicQueue &operator=(const AtomicQueue &) = delete;

        bool push(const T &data)
        {
            const size_t current_tail = tail_.load(std::memory_order_relaxed);
            const size_t next_tail = (current_tail + 1) & (Capacity - 1);

            if (next_tail == head_.load(std::memory_order_acquire))
            {
                return false;
            }

            ring_[current_tail] = data;
            tail_.store(next_tail, std::memory_order_release);
            return true;
        }
        bool pop(T &result)
        {
            const size_t current_head = head_.load(std::memory_order_relaxed);
            if (current_head == tail_.load(std::memory_order_acquire))
            {
                return false;
            }

            result = ring_[current_head];
            head_.store((current_head + 1) & (Capacity - 1), std::memory_order_release);
            return true;
        }

    private:
        std::unique_ptr<T[]> ring_;

        alignas(64) std::atomic<size_t> head_;
        alignas(64) std::atomic<size_t> tail_;
    };

}