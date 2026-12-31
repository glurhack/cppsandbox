#include <algorithm>
#include <gtest/gtest.h>
#include <leetcode/two_sum.h>
#include <print>
#include <ranges>
#include <vector>

TEST(leetcode, two_sum_map)
{
    // Test 1
    std::vector<int> input1{2, 7, 11, 15};
    int target1 = 9;

    auto outcome1 = leetcode::two_sum_map(input1, target1);
    std::ranges::sort(outcome1);

    std::vector expected_outcome1{0, 1};
    EXPECT_EQ(outcome1, expected_outcome1);

    // TEST 2
    std::vector<int> input2{3, 2, 4};
    int target2 = 6;

    auto outcome2 = leetcode::two_sum_map(input2, target2);
    std::ranges::sort(outcome2);

    std::vector expected_outcome2{1, 2};
    EXPECT_EQ(outcome2, expected_outcome2) << "Can\'t use the same value twice";

    // Test 3
    std::vector<int> input3{3, 3};
    int target3 = 6;

    auto outcome3 = leetcode::two_sum_map(input3, target3);
    std::ranges::sort(outcome3);

    std::vector expected_outcome3{0, 1};
    EXPECT_EQ(outcome3, expected_outcome3) << "Support input where same value appears more than once";
}

TEST(leetcode, two_sum_btree)
{
    // Test 1
    std::vector<int> input1{2, 7, 11, 15};
    int target1 = 9;

    auto outcome1 = leetcode::two_sum_btree(input1, target1);
    std::ranges::sort(outcome1);

    std::vector expected_outcome1{0, 1};
    EXPECT_EQ(outcome1, expected_outcome1);

    // TEST 2
    std::vector<int> input2{3, 2, 4};
    int target2 = 6;

    auto outcome2 = leetcode::two_sum_btree(input2, target2);
    std::ranges::sort(outcome2);

    std::vector expected_outcome2{1, 2};
    EXPECT_EQ(outcome2, expected_outcome2) << "Can\'t use the same value twice";

    // Test 3
    std::vector<int> input3{3, 3};
    int target3 = 6;

    auto outcome3 = leetcode::two_sum_btree(input3, target3);
    std::ranges::sort(outcome3);

    std::vector expected_outcome3{0, 1};
    EXPECT_EQ(outcome3, expected_outcome3) << "Support input where same value appears more than once";
}
