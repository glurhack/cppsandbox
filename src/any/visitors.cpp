#include <print>
#include <string>
#include <variant>

template <typename... Ts>
struct overload : Ts...
{
    using Ts::operator()...;
};

int main()
{

    std::variant<int, std::string> variant{"miao"};
    std::visit(overload{
                   [](int int_arg) { std::println("int({})", int_arg); },
                   [](std::string str_arg) { std::println("str({})", str_arg); },
               },
               variant);

    return 0;
}
