# SPSC Ring Buffer

A C++ implementation of a lock-free single-producer single-consumer (SPSC) ring buffer.

## Features

- Thread-safe for one writer thread and one reader thread
- No mutexes or blocking synchronization mechanisms
- Static memory allocation
- Template parameters: T (data type) and CAPACITY (buffer size)
- Type T requires only copy constructor and assignment operator
- Copy constructor and assignment operator implemented
- Objects are destroyed immediately after extraction
- Objects remain in queue until overwritten by new data
- Actual capacity is CAPACITY-1 elements to distinguish full/empty states

## Unit Tests

This implementation includes comprehensive unit tests using Google Test framework.

### Building and Running Tests

1. Install Google Test and CMake:
   ```bash
   # On Ubuntu/Debian:
   sudo apt-get install libgtest-dev cmake
   cd /usr/src/gtest
   sudo cmake CMakeLists.txt
   sudo make
   sudo cp lib/*.a /usr/lib
   
   # On other systems, you might need to build from source
   ```

2. Build the tests:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

3. Run the tests:
   ```bash
   ./spsc_ring_buffer_tests
   ```

### Test Coverage

The tests cover:
- Basic functionality (push/pop operations)
- Edge cases (empty buffer, full buffer)
- Copy constructor and assignment operator
- Self-assignment
- Thread safety with producer-consumer scenarios
- High contention scenarios
- Different data types
- Buffer wraparound behavior
