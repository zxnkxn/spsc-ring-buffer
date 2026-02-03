cmake_minimum_required(VERSION 3.14)
project(spsc_ring_buffer_tests)

# Set C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Google Test package
find_package(GTest REQUIRED)

# Create executable for tests
add_executable(spsc_ring_buffer_tests
    tests/test_main.cpp
    tests/test_spsc_ring_buffer.cpp
    tests/test_thread_safety.cpp
)

# Include directories
target_include_directories(spsc_ring_buffer_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Link with Google Test and threads
target_link_libraries(spsc_ring_buffer_tests 
    GTest::gtest 
    GTest::gtest_main 
    pthread
)