#pragma once
#include <boost/asio.hpp>

namespace asio = boost::asio;
using boost::asio::ip::tcp;
using boost_error = boost::system::error_code;
namespace sandbox
{
template <typename... Steps>
boost_error run_steps(Steps &&...steps)
{
    boost_error error;
    [[maybe_unused]] auto const steps_ok = ((static_cast<void>(std::forward<Steps>(steps)(error)), !error) && ...);
    return error;
}
} // namespace sandbox
