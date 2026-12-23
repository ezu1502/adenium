#pragma once
#include <iostream>
#include <string>
#include <cstddef>

namespace rosetools{
    void runtime_error(const std::string& error_message);
    void invalid_argument(const std::string& error_message);
}

namespace rosetools::constants {
    constexpr std::size_t INDENT_SIZE = 4;
}

