#include "two_sum.h"

#include <algorithm>
#include <print>
#include <ranges>
#include <unordered_map>

namespace leetcode
{

std::vector<int> two_sum_map(std::vector<int> nums, int target)
{
    if (nums.size() >= 2)
    {
        std::unordered_map<int, int> umap{};

        std::println("Build map {} from {}", umap, nums);
        for (auto const [index, value] : std::views::enumerate(nums))
        {
            auto current_value = target - value;
            std::println("Looking for {} into map {}", current_value, umap);
            if (auto kv_pair = umap.find(current_value);
                kv_pair != std::end(umap)
                and kv_pair->second != index)
            {
                return {static_cast<int>(index), kv_pair->second};
            }

            umap[value] = static_cast<int>(index);
        }
    }

    return {};
}

std::vector<int> two_sum_btree(std::vector<int> nums, int target)
{
    if (nums.size() >= 2)
    {
        auto sorted_nums = nums | std::views::enumerate | std::ranges::to<std::vector>();
        std::ranges::sort(sorted_nums, std::ranges::less{}, [](auto const &element) { return std::get<1>(element); });
        for (auto const &[index, value] : sorted_nums)
        {
            auto new_target = target - value;
            if (auto const iterator = std::ranges::lower_bound(sorted_nums | std::views::drop(index + 1), new_target, std::ranges::less{}, [](auto const &element) { return std::get<1>(element); });
                iterator != std::end(sorted_nums)
                and std::get<1>(*iterator) == new_target)
            {
                return {static_cast<int>(index), static_cast<int>(std::get<0>(*iterator))};
            }
        }
    }

    return {};
}

} // namespace leetcode
