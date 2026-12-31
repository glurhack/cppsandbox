#include <algorithm>
#include <cstddef>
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
}

template <typename T>
std::size_t qs_partition(std::span<T> spn)
{
    auto pivot_point = static_cast<std::size_t>(std::size(spn) / 2);
    T const pivot_value = spn.at(pivot_point);

    auto end_it = std::prev(std::end(spn));
    std::iter_swap(std::begin(spn) + static_cast<std::ptrdiff_t>(pivot_point), end_it);

    auto last_it = std::begin(spn);
    for (auto it = last_it; it != std::end(spn); ++it)
    {
        if (*it < pivot_value)
        {
            std::iter_swap(it, last_it);
            ++last_it;
        }
    }
    std::iter_swap(last_it, end_it);
    auto const pivot_point_final = static_cast<std::size_t>(std::distance(std::begin(spn), last_it));
    return pivot_point_final;
}

template <typename T>
void quick_sort(std::span<T> spn)
{
    if (std::size(spn) < 2) return;

    auto pivot_point = qs_partition(spn);
    quick_sort(spn.subspan(0, pivot_point));
    quick_sort(spn.subspan(pivot_point + 1));
}

int main()
{
    std::array<int, 10> array{};
    std::mt19937 dre{0};
    std::uniform_int_distribution distribution{0, 100};
    std::ranges::generate(array, [&]() { return distribution(dre); });
    std::println("Elements {}", array);

    std::span test_span{array};
    auto p_point = static_cast<std::size_t>(std::floor((std::size(test_span) - 1) / 2));
    auto subspan_a = test_span.subspan(0, p_point + 1);
    auto subspan_b = test_span.subspan(p_point + 1, std::size(test_span) - p_point - 1);
    std::println("p_point {} subspan_a (off={},len={})={}, subspan_b (off={},len={})={}", p_point, 0, p_point + 1, subspan_a, p_point + 1, std::size(test_span) - p_point - 1, subspan_b);

    auto array_copy = array;
    std::println("selection_sort before={}", array_copy);
    selection_sort<int>(std::span{array_copy});
    std::println("selection_sort after={}", array_copy);

    array_copy = array;
    std::println("selection_sort_2 before={}", array_copy);
    selection_sort_2<int>(std::span{array_copy});
    std::println("selection_sort_2 after={}", array_copy);
    array_copy = array;
    std::println("quick_sort before={}", array_copy);
    quick_sort<int>(std::span{array_copy});
    std::println("quick_sort after={}", array_copy);

    return 0;
}
