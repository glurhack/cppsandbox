#include <boost/throw_exception.hpp>
#include <cstdlib>
#include <print>

namespace boost
{

void throw_exception(std::exception const &exception)
{
    std::println(stderr, "Fatal Boost error (exceptions disabled): {}", exception.what());
    std::abort();
}

void throw_exception(std::exception const &exception, boost::source_location const &loc)
{
    std::println(stderr, "Fatal Boost error at {}:{} ({}): {}",
                 loc.file_name(), loc.line(), loc.function_name(), exception.what());
    std::abort();
}

} // namespace boost
