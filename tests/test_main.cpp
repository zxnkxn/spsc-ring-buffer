#include <gtest/gtest.h>

// Main function for running all tests
// Google Test framework will automatically discover and run all TEST() functions
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}