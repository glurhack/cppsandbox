#include "echo_common.hpp"

#include <print>
#include <string_view>

using boost::asio::ip::tcp;

int main()
{

    boost::asio::io_context io_context;
    tcp::socket socket{io_context};
    boost::asio::ip::address address;

    std::array<std::byte, 1024> buffer{};
    std::size_t reply_len = 0;

    boost_error error_code = sandbox::run_steps(
        [&](boost_error &error_arg)
        { address = boost::asio::ip::make_address("127.0.0.1", error_arg); },
        [&](boost_error &error_arg)
        { return socket.connect(tcp::endpoint{address, 12345}, error_arg); },
        [&](boost_error &error_arg)
        { boost::asio::write(socket, boost::asio::buffer("Hello from syncrhonous Boost.Asio!"), error_arg); },
        [&](boost_error &error_arg)
        { reply_len = socket.read_some(boost::asio::buffer(buffer), error_arg); });

    boost_error ignored;
    if (socket.shutdown(tcp::socket::shutdown_both, ignored).failed() or socket.close(ignored).failed())
    {
        std::println(stderr, "Client shutdown failed {}", ignored.failed());
    }

    if (error_code.failed())
    {
        std::println(stderr, "Client failed {}", error_code.message());
        return 1;
    }

    std::println("Server replied with message: len={} content={}", reply_len, std::string_view{reinterpret_cast<char const *>(buffer.data()), reply_len});

    return 0;
}
