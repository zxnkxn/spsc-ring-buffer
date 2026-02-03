#pragma once

#include <atomic>
#include <cstddef>
#include <new>

// Template single-producer single-consumer (SPSC) lock-free ring buffer
// T - type of stored elements
// CAPACITY - maximum number of elements in the buffer
template <typename T, std::size_t CAPACITY>
class SpscRingBuffer
{
public:
    // Default constructor
    // Initializes read and write indices to zero
    SpscRingBuffer()
        : m_writeIndex(0)
        , m_readIndex(0)
    {}

    // Copy constructor
    // Creates a new queue with the same elements as the source
    SpscRingBuffer(const SpscRingBuffer& other)
        : m_writeIndex(other.m_writeIndex.load(std::memory_order_acquire))
        , m_readIndex(other.m_readIndex.load(std::memory_order_acquire))
    {
        // Copy only valid elements
        std::size_t r = m_readIndex.load(std::memory_order_relaxed);
        std::size_t w = m_writeIndex.load(std::memory_order_relaxed);

        // Copy all elements from read index to write index
        while (r != w)
        {
            // Construct new object of type T in storage at index r
            // using copy constructor from the other buffer
            new (&m_storage[r]) T(*other.ptrAt(r));
            r = nextIndex(r);
        }
    }

    // Assignment operator
    // Assigns current queue values from another queue
    SpscRingBuffer& operator=(const SpscRingBuffer& other)
    {
        // Check for self-assignment
        if (this == &other)
            return *this;

        // Clear current queue before assignment
        clear();

        // Copy indices from the other queue
        m_readIndex.store(
            other.m_readIndex.load(std::memory_order_acquire),
            std::memory_order_release);

        m_writeIndex.store(
            other.m_writeIndex.load(std::memory_order_acquire),
            std::memory_order_release);

        std::size_t r = m_readIndex.load(std::memory_order_relaxed);
        std::size_t w = m_writeIndex.load(std::memory_order_relaxed);

        // Copy all elements from read index to write index
        while (r != w)
        {
            // Construct new object of type T in storage at index r
            // using copy constructor from the other buffer
            new (&m_storage[r]) T(*other.ptrAt(r));
            r = nextIndex(r);
        }

        return *this;
    }

    // Destructor
    // Releases resources used by the queue
    ~SpscRingBuffer()
    {
        // Clear the queue before destruction
        clear();
    }

    // Push an element into the queue
    // Returns false if the queue is full
    bool push(const T& value)
    {
        // Load current write index
        std::size_t write = m_writeIndex.load(std::memory_order_relaxed);
        // Calculate next write index
        std::size_t next = nextIndex(write);

        // Check if the queue is full
        // If next write index equals read index, the queue is full
        if (next == m_readIndex.load(std::memory_order_acquire))
            return false;

        // Construct new object of type T in storage at write index
        // using copy constructor from the provided value
        new (&m_storage[write]) T(value);

        // Update write index
        m_writeIndex.store(next, std::memory_order_release);
        return true;
    }

    // Pop an element from the queue
    // Returns false if the queue is empty
    bool pop(T& out)
    {
        // Load current read index
        std::size_t read = m_readIndex.load(std::memory_order_relaxed);

        // Check if the queue is empty
        // If read index equals write index, the queue is empty
        if (read == m_writeIndex.load(std::memory_order_acquire))
            return false;

        // Get pointer to object at read index
        T* obj = ptrAt(read);
        // Copy object value to output parameter
        out = *obj;
        // Destroy object immediately after extraction
        obj->~T();

        // Update read index
        m_readIndex.store(nextIndex(read), std::memory_order_release);
        return true;
    }

private:
    // Storage type with proper alignment
    using Storage = typename std::aligned_storage<
        sizeof(T),
        alignof(T)
    >::type;

    // Static array for storing queue elements
    // Note: Actual capacity is CAPACITY-1 to distinguish full/empty states
    Storage m_storage[CAPACITY];

    // Atomic indices for thread safety
    std::atomic<std::size_t> m_writeIndex;
    std::atomic<std::size_t> m_readIndex;

    // Calculate next index with wraparound
    static constexpr std::size_t nextIndex(std::size_t index)
    {
        // Return next index modulo buffer capacity
        return (index + 1) % CAPACITY;
    }

    // Convert index to pointer to object of type T
    T* ptrAt(std::size_t index)
    {
        // Cast storage pointer to T pointer
        return reinterpret_cast<T*>(&m_storage[index]);
    }

    // Const version of index to pointer conversion
    const T* ptrAt(std::size_t index) const
    {
        // Cast storage pointer to const T pointer
        return reinterpret_cast<const T*>(&m_storage[index]);
    }

    // Clear the queue by destroying all elements
    void clear()
    {
        // Load current read and write indices
        std::size_t r = m_readIndex.load(std::memory_order_relaxed);
        std::size_t w = m_writeIndex.load(std::memory_order_relaxed);

        // Destroy all elements from read index to write index
        while (r != w)
        {
            // Explicitly call destructor for object
            ptrAt(r)->~T();
            r = nextIndex(r);
        }

        // Reset indices to initial state
        m_readIndex.store(0, std::memory_order_relaxed);
        m_writeIndex.store(0, std::memory_order_relaxed);
    }
};
