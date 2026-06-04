#include <iostream>
#include <thread> // Required to spawn threads
#include <chrono> // Required to simulate time delays
#include "RingBuffer.hpp"

LockFreeRingBuffer<int, 5> buffer;

void producerWork() {
    for (int i = 1; i <= 10; ++i) {
        while (!buffer.push(i)) {
            std::this_thread::sleep_for(std::chrono::microseconds(10));
        }
        std::cout << "[Producer] Dropped off data: " << i << "\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void consumerWork() {
    int itemsReceived = 0;
    while (itemsReceived < 10) {
        auto data = buffer.pop();
        
        if (data.has_value()) {
            std::cout << "[Consumer]   Picked up data: " << data.value() << "\n";
            itemsReceived++;
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
}

int main() {
    std::cout << "Starting the dual-thread data highway...\n\n";


    std::jthread producerThread(producerWork);
    std::jthread consumerThread(consumerWork);

    // waits for both threads to finish before main exits.
    return 0;
}