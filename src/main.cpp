#include "base.h"

#include <algorithm>
#include <boost/asio.hpp>
#include <boost/asio/io_context.hpp>
#include <cassert>
#include <print>
#include <ranges>
#include <tuple>

struct SToCompare
{
    int v{};
    bool operator==(SToCompare const &other) const
    {
        return v == other.v;
    }
    bool operator==(int const &other) const
    {
        return v == other;
    }
};

bool operator==(std::vector<SToCompare> const &v1, std::vector<int> const &v2)
{
    auto range = std::views::zip(v1, v2);
    static_assert(std::ranges::viewable_range<decltype(range)>);
    return std::ranges::find_if(range, [](auto const &tpl) { return std::get<0>(tpl) != std::get<1>(tpl); }) == std::ranges::next(std::begin(range), std::end(range));
}

int main()
{

    int a, b, c;
    int a1{11}, b1{22}, c1{33};
    std::tie(a, b, c) = std::tie(a1, b1, c1);
    std::println("{} {} {}", a, b, c);

    std::vector<SToCompare> stocompare{{33}, {44}};
    std::vector<int> stocompare2{33, 44};
    std::println("Equals {}", std::ranges::equal(stocompare2, stocompare, {}, {}, &SToCompare::v));

    return 0;
}
