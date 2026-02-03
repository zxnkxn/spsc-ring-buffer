#include <gtest/gtest.h>
#include "spsc_ring_buffer.hpp"

// Test fixture for SPSC ring buffer tests
// This fixture creates a buffer with capacity of 3 elements for testing
// Note: Actual capacity is 2 elements due to full/empty state distinction
class SpscRingBufferTest : public ::testing::Test {
protected:
    // Create a buffer that can hold 3 integers for testing
    // Actual capacity is 2 elements
    SpscRingBuffer<int, 3> buffer;
};

// Test that a newly created buffer is empty
// When we create a buffer, it should be empty and not allow popping
TEST_F(SpscRingBufferTest, NewBufferIsEmpty) {
    // Create an integer to store the popped value
    int value;
    
    // Try to pop from an empty buffer - this should fail
    EXPECT_FALSE(buffer.pop(value)) << "Popping from an empty buffer should return false";
    
    // The buffer should have space for 2 elements when empty (capacity-1)
    EXPECT_TRUE(buffer.push(1)) << "Should be able to push to an empty buffer";
    EXPECT_TRUE(buffer.push(2)) << "Should be able to push a second element";
    
    // After pushing 2 elements, the buffer should be full
    EXPECT_FALSE(buffer.push(3)) << "Buffer should be full after pushing 2 elements";
}

// Test basic push and pop operations
// Verify that elements are stored and retrieved in FIFO order
TEST_F(SpscRingBufferTest, BasicPushPop) {
    // Push some elements into the buffer (max 2 elements)
    EXPECT_TRUE(buffer.push(42)) << "First push should succeed";
    EXPECT_TRUE(buffer.push(100)) << "Second push should succeed";
    
    // Third push should fail because buffer is full
    EXPECT_FALSE(buffer.push(200)) << "Third push should fail - buffer is full";
    
    // Pop elements and verify they come out in the correct order
    int value;
    
    // First element should be 42 (FIFO order)
    EXPECT_TRUE(buffer.pop(value)) << "First pop should succeed";
    EXPECT_EQ(42, value) << "First popped value should be 42";
    
    // Second element should be 100
    EXPECT_TRUE(buffer.pop(value)) << "Second pop should succeed";
    EXPECT_EQ(100, value) << "Second popped value should be 100";
    
    // Buffer should now be empty
    EXPECT_FALSE(buffer.pop(value)) << "Pop from empty buffer should fail";
}

// Test buffer full condition
// Verify that pushing to a full buffer fails correctly
TEST_F(SpscRingBufferTest, BufferFull) {
    // Fill the buffer completely (2 elements max)
    EXPECT_TRUE(buffer.push(1)) << "First push should succeed";
    EXPECT_TRUE(buffer.push(2)) << "Second push should succeed";
    
    // Next push should fail because buffer is full
    EXPECT_FALSE(buffer.push(3)) << "Push to full buffer should fail";
    
    // After popping one element, we should be able to push again
    int value;
    EXPECT_TRUE(buffer.pop(value)) << "Pop should succeed";
    EXPECT_TRUE(buffer.push(3)) << "Push should succeed after popping";
}

// Test buffer wraparound behavior
// Verify that the buffer correctly handles wraparound when elements are consumed
TEST_F(SpscRingBufferTest, Wraparound) {
    // Fill the buffer (2 elements max)
    EXPECT_TRUE(buffer.push(1)) << "Push 1 should succeed";
    EXPECT_TRUE(buffer.push(2)) << "Push 2 should succeed";
    
    // Pop one element to make space
    int value;
    EXPECT_TRUE(buffer.pop(value)) << "Pop should succeed";
    EXPECT_EQ(1, value) << "Popped value should be 1";
    
    // Now we can push another element (this will wrap around)
    EXPECT_TRUE(buffer.push(3)) << "Push 3 should succeed after popping";
    
    // Pop remaining elements and verify order
    EXPECT_TRUE(buffer.pop(value)) << "Pop 2 should succeed";
    EXPECT_EQ(2, value) << "Second popped value should be 2";
    
    EXPECT_TRUE(buffer.pop(value)) << "Pop 3 should succeed";
    EXPECT_EQ(3, value) << "Third popped value should be 3";
    
    // Buffer should now be empty
    EXPECT_FALSE(buffer.pop(value)) << "Pop from empty buffer should fail";
}

// Test copy constructor
// Verify that a buffer can be copied correctly
TEST_F(SpscRingBufferTest, CopyConstructor) {
    // Fill the original buffer (max 2 elements)
    EXPECT_TRUE(buffer.push(10));
    EXPECT_TRUE(buffer.push(20));
    
    // Create a copy of the buffer
    SpscRingBuffer<int, 3> bufferCopy(buffer);
    
    // Both buffers should have the same contents
    int value;
    EXPECT_TRUE(bufferCopy.pop(value)) << "Copy should have first element";
    EXPECT_EQ(10, value) << "First element should be 10";
    
    EXPECT_TRUE(bufferCopy.pop(value)) << "Copy should have second element";
    EXPECT_EQ(20, value) << "Second element should be 20";
    
    EXPECT_FALSE(bufferCopy.pop(value)) << "Copy should be empty after popping all elements";
    
    // Original buffer should still have its elements
    EXPECT_TRUE(buffer.pop(value)) << "Original buffer should still have first element";
    EXPECT_EQ(10, value) << "Original first element should be 10";
    
    EXPECT_TRUE(buffer.pop(value)) << "Original buffer should still have second element";
    EXPECT_EQ(20, value) << "Original second element should be 20";
}

// Test assignment operator
// Verify that a buffer can be assigned correctly
TEST_F(SpscRingBufferTest, AssignmentOperator) {
    // Fill the source buffer (max 2 elements)
    EXPECT_TRUE(buffer.push(30));
    EXPECT_TRUE(buffer.push(40));
    
    // Create another buffer and assign the first buffer to it
    SpscRingBuffer<int, 3> bufferAssigned;
    bufferAssigned = buffer;
    
    // Assigned buffer should have the same contents
    int value;
    EXPECT_TRUE(bufferAssigned.pop(value)) << "Assigned buffer should have first element";
    EXPECT_EQ(30, value) << "First element should be 30";
    
    EXPECT_TRUE(bufferAssigned.pop(value)) << "Assigned buffer should have second element";
    EXPECT_EQ(40, value) << "Second element should be 40";
    
    EXPECT_FALSE(bufferAssigned.pop(value)) << "Assigned buffer should be empty after popping all elements";
    
    // Source buffer should still have its elements
    EXPECT_TRUE(buffer.pop(value)) << "Source buffer should still have first element";
    EXPECT_EQ(30, value) << "Source first element should be 30";
    
    EXPECT_TRUE(buffer.pop(value)) << "Source buffer should still have second element";
    EXPECT_EQ(40, value) << "Source second element should be 40";
}

// Test self-assignment
// Verify that assigning a buffer to itself works correctly
TEST_F(SpscRingBufferTest, SelfAssignment) {
    // Fill the buffer (max 2 elements)
    EXPECT_TRUE(buffer.push(50));
    EXPECT_TRUE(buffer.push(60));
    
    // Assign buffer to itself (this should not cause issues)
    buffer = buffer;
    
    // Buffer should still have its elements
    int value;
    EXPECT_TRUE(buffer.pop(value)) << "Buffer should still have first element after self-assignment";
    EXPECT_EQ(50, value) << "First element should be 50";
    
    EXPECT_TRUE(buffer.pop(value)) << "Buffer should still have second element after self-assignment";
    EXPECT_EQ(60, value) << "Second element should be 60";
}

// Test with different data types
// Verify that the buffer works with different types
TEST_F(SpscRingBufferTest, DifferentTypes) {
    // Test with string type (max 2 elements)
    SpscRingBuffer<std::string, 3> stringBuffer;
    EXPECT_TRUE(stringBuffer.push("Hello"));
    EXPECT_TRUE(stringBuffer.push("World"));
    
    // Third push should fail because buffer is full
    EXPECT_FALSE(stringBuffer.push("!")) << "Third push should fail - buffer is full";
    
    std::string value;
    EXPECT_TRUE(stringBuffer.pop(value)) << "Should be able to pop string";
    EXPECT_EQ("Hello", value) << "First string should be 'Hello'";
    
    EXPECT_TRUE(stringBuffer.pop(value)) << "Should be able to pop second string";
    EXPECT_EQ("World", value) << "Second string should be 'World'";
    
    // Buffer should now be empty
    EXPECT_FALSE(stringBuffer.pop(value)) << "Pop from empty buffer should fail";
}