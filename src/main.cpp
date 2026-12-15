#include "base.h"

#include <boost/asio.hpp>
#include <boost/asio/io_context.hpp>
#include <cassert>

int main()
{
    boost::asio::io_context io_context;

    Base::print();

    return 0;
}
