#include <gtest/gtest.h>
#include <thread>
#include <vector>
#include "spsc_ring_buffer.hpp"

// Test thread safety with producer-consumer scenario
// This test verifies that the SPSC buffer works correctly with one producer and one consumer thread
TEST(ThreadSafetyTest, ProducerConsumer) {
    // Create a buffer with capacity for 100 elements
    SpscRingBuffer<int, 100> buffer;
    
    // Number of elements to produce
    const int numElements = 50;
    
    // Flag to signal when producer is done
    bool producerDone = false;
    
    // Producer thread function
    // This thread will push elements into the buffer
    auto producer = std::thread([&buffer, &producerDone, numElements]() {
        for (int i = 0; i < numElements; ++i) {
            // Keep trying to push until successful
            while (!buffer.push(i)) {
                // Brief pause to avoid busy waiting
                std::this_thread::yield();
            }
        }
        // Signal that producer is done
        producerDone = true;
    });
    
    // Consumer thread function
    // This thread will pop elements from the buffer
    auto consumer = std::thread([&buffer, &producerDone, numElements]() {
        for (int i = 0; i < numElements; ++i) {
            int value;
            // Keep trying to pop until successful
            while (!buffer.pop(value)) {
                // If producer is done and we can't pop, we have an issue
                if (producerDone && i < numElements) {
                    // Brief pause to avoid busy waiting
                    std::this_thread::yield();
                }
            }
            // Verify that we got the expected value
            EXPECT_EQ(i, value) << "Received unexpected value " << value << " expected " << i;
        }
    });
    
    // Wait for both threads to complete
    producer.join();
    consumer.join();
    
    // Buffer should be empty when both threads are done
    int value;
    EXPECT_FALSE(buffer.pop(value)) << "Buffer should be empty after producer-consumer test";
}

// Test high contention scenario
// This test verifies that the buffer works correctly under high load
TEST(ThreadSafetyTest, HighContention) {
    // Create a small buffer to increase contention
    SpscRingBuffer<int, 10> buffer;
    
    // Number of elements to produce
    const int numElements = 1000;
    
    // Flag to signal when producer is done
    bool producerDone = false;
    
    // Producer thread that pushes many elements
    auto producer = std::thread([&buffer, &producerDone, numElements]() {
        for (int i = 0; i < numElements; ++i) {
            // Keep trying to push until successful
            while (!buffer.push(i)) {
                // Brief pause to avoid busy waiting
                std::this_thread::yield();
            }
        }
        // Signal that producer is done
        producerDone = true;
    });
    
    // Consumer thread that pops all elements
    auto consumer = std::thread([&buffer, &producerDone, numElements]() {
        for (int i = 0; i < numElements; ++i) {
            int value;
            // Keep trying to pop until successful
            while (!buffer.pop(value)) {
                // Brief pause to avoid busy waiting
                std::this_thread::yield();
            }
            // Verify that we got the expected value
            EXPECT_EQ(i, value) << "Received unexpected value " << value << " expected " << i;
        }
    });
    
    // Wait for both threads to complete
    producer.join();
    consumer.join();
    
    // Buffer should be empty when both threads are done
    int value;
    EXPECT_FALSE(buffer.pop(value)) << "Buffer should be empty after high contention test";
}