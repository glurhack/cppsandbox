#include "echo_common.hpp"

#include <boost/asio.hpp>
#include <boost/asio/io_context.hpp>
#include <print>

using boost::asio::ip::tcp;
void handle_client(tcp::socket &socket)
{
    std::array<std::byte, 1024> buffer{};
    for (;;)
    {
        boost_error error_code;
        std::size_t bytes_read = socket.read_some(asio::buffer(buffer), error_code);
        if (error_code.failed())
        {
            if (error_code != asio::error::eof)
            {
                std::println(stderr, "Read error {}", error_code.message());
            }
            break;
        }

        asio::write(socket, asio::buffer(buffer, bytes_read), error_code);
        if (error_code.failed())
        {
            std::println(stderr, "Write error {}", error_code.message());
            break;
        }
    }

    boost_error ignored;
    if (socket.shutdown(tcp::socket::shutdown_both, ignored).failed() or socket.close(ignored).failed())
    {
        std::println(stderr, "Shutdown failed {}", ignored.message());
    }
}

int main()
{
    boost::asio::io_context io_context{};
    auto endpoint = tcp::endpoint{tcp::v4(), 12345};

    tcp::acceptor acceptor{io_context};
    auto error = sandbox::run_steps(
        [&](boost_error &arg_error)
        { return acceptor.open(endpoint.protocol(), arg_error); },
        [&](boost_error &arg_error)
        { return acceptor.set_option(tcp::acceptor::reuse_address(true), arg_error); },
        [&](boost_error &arg_error)
        { return acceptor.bind(endpoint, arg_error); },
        [&](boost_error &arg_error)
        { return acceptor.listen(asio::socket_base::max_listen_connections, arg_error); });

    if (error)
    {
        std::println(stderr, "Server init failed {}", error.message());
    }

    for (;;)
    {
        std::println("Listening...");
        tcp::socket socket{io_context};
        if (acceptor.accept(socket, error).failed())
        {
            std::println(stderr, "Accept error {}", error.message());
            continue;
        }
        std::println("Client connected");
        handle_client(socket);
        std::println("Client disconnected");
    }

    return 0;
}
