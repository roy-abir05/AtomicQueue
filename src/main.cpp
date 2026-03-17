#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include "atomic_queue/AtomicQueue.hpp"

using namespace aq;

int main()
{
    const size_t QUEUE_CAPACITY = 1024;
    const int TOTAL_ELEMENTS = 1000000;

    AtomicQueue<int, QUEUE_CAPACITY> queue;

    auto start_time = std::chrono::high_resolution_clock::now();

    std::jthread producer([&]()
                          {
        for (int i = 1; i <= TOTAL_ELEMENTS; ++i) {
            while (!queue.push(i)) {
                std::this_thread::yield(); 
            }
        } });

    long long checksum = 0;
    std::jthread consumer([&]()
                          {
        int received_count = 0;
        while (received_count < TOTAL_ELEMENTS) {
            int val;
            if (queue.pop(val)) {
                checksum += val;
                received_count++;
            } else {
                std::this_thread::yield();
            }
        } });

    producer.join();
    consumer.join();

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end_time - start_time;

    std::cout << "------------------------------------" << std::endl;
    std::cout << "AtomicQueue SPSC Test Complete" << std::endl;
    std::cout << "Elements Processed: " << TOTAL_ELEMENTS << std::endl;
    std::cout << "Time Elapsed:      " << elapsed.count() << "s" << std::endl;
    std::cout << "Throughput:        " << (TOTAL_ELEMENTS / elapsed.count()) / 1e6 << " million ops/sec" << std::endl;
    std::cout << "Checksum:          " << checksum << " (Verify: " << (1LL * TOTAL_ELEMENTS * (TOTAL_ELEMENTS + 1) / 2) << ")" << std::endl;
    std::cout << "------------------------------------" << std::endl;

    return 0;
}