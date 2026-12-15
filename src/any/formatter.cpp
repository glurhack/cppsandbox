#include <algorithm>
#include <format>
#include <iostream>
#include <iterator>
#include <print>
#include <ranges>
#include <string_view>
using namespace std::string_view_literals;

struct Cls
{
    int val{};
    float flo{};
    std::string string;
};

template <>
struct std::formatter<Cls>
{
    static constexpr auto parse(std::format_parse_context &ctx)
    {
        return ctx.begin();
    }
    static auto format(const Cls &cls, std::format_context &ctx)
    {
        return std::format_to(ctx.out(), "Cls({}, {}, {})", cls.val, cls.flo, cls.string);
    }
};

struct IntWrapper
{
    int val{};
};
template <>
struct std::formatter<IntWrapper>
{
    static constexpr auto parse(std::format_parse_context &ctx)
    {
        return ctx.begin();
    }
    static auto format(IntWrapper wrapper, std::format_context &ctx)
    {
        return std::format_to(ctx.out(), "int({})", wrapper.val);
    }
};

int main()
{

    Cls cls{.val = 22, .flo = 33.3F, .string = "miagolo male"};
    std::println("Cls = {}", cls);

    std::array<std::string, 2> strings{"alpha", "beta"};
    // faster - writes raw characters into underling stream
    std::ranges::copy(strings | std::views::join, std::ostreambuf_iterator<char>(std::cout));
    std::println();
    // slower - format every element
    std::ranges::copy(strings, std::ostream_iterator<std::string>(std::cout));
    std::println();

    // This allocate string for every int
    std::array vals{1, 2, 3, 4, 5};
    std::ranges::copy(vals
                          | std::views::transform([](int val) { return std::format("int({})", val); })
                          | std::views::join_with(", "sv),
                      std::ostream_iterator<char>(std::cout));
    std::println();
    std::println("println: {:s}", vals | std::views::transform([](int val) { return std::format("{}", IntWrapper{.val = val}); }) | std::views::join_with(", "sv));

    std::format_to(std::ostream_iterator<char>(std::cout), "format_to {}", 22);

    return 0;
}
