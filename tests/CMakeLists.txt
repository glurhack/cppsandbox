
include(GoogleTest)

add_executable(test_leetcode leetcode.cpp)
target_include_directories(test_leetcode PUBLIC ../src/)
target_link_libraries(test_leetcode PRIVATE leetcode GTest::gtest_main)

gtest_discover_tests(test_leetcode)
