#pragma once
#include <array>
#include <atomic>
#include <optional>

template <typename T, size_t Capacity>
class LockFreeRingBuffer {
private:
    std::array<T, Capacity> m_buffer;

    std::atomic<size_t> m_head{0}; // Read position (Consumer)
    std::atomic<size_t> m_tail{0}; // Write position (Producer)

public:
    bool push(const T& item) {
=        size_t current_tail = m_tail.load();
        size_t current_head = m_head.load();

        if ((current_tail + 1) % Capacity == current_head) {
            return false; 
        }

        m_buffer[current_tail] = item;

        m_tail.store((current_tail + 1) % Capacity);
        return true; 
    }

    std::optional<T> pop() {
        size_t current_head = m_head.load();
        size_t current_tail = m_tail.load();


        if (current_head == current_tail) {
            return std::nullopt; 
        }

        T item = m_buffer[current_head];

        m_head.store((current_head + 1) % Capacity);
        return item;
    }
};