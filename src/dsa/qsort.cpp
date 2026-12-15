#include <algorithm>
#include <iterator>
#include <print>
#include <random>
#include <ranges>

template <typename T>
void selection_sort(std::span<T> spn)
{
    for (auto &&[index, value] : spn | std::views::enumerate)
    {
        if (spn.size() - static_cast<std::size_t>(index) < 2)
        {
            break;
        }

        auto min_element = std::ranges::min_element(spn.subspan(static_cast<std::size_t>(index + 1), spn.size() - static_cast<std::size_t>(index + 1)));
        std::swap(value, *min_element);
    }
    std::println("selection sort {}", spn);
}

template <typename T>
void selection_sort_2(std::span<T> spn)
{
    for (auto spn_it = std::begin(spn); spn_it != std::end(spn); ++spn_it)
    {

        if (std::distance(spn_it, std::end(spn)) < 2)
        {
            break;
        }

        auto min_it = std::min_element(std::next(spn_it), spn.end());
        if (*spn_it > *min_it)
        {
            std::iter_swap(spn_it, min_it);
        }
    }
    std::println("selection sort 2 {}", spn);
}
int main()
{
    std::array<int, 10> array{};
    std::mt19937 dre{1};
    std::uniform_int_distribution distribution{0, 100};
    std::ranges::generate(array, [&]() { return distribution(dre); });
    std::println("Elements {}", array);

    auto array_copy = array;
    selection_sort<int>(std::span{array_copy});

    array_copy = array;
    selection_sort_2<int>(std::span{array_copy});
    return 0;
}
