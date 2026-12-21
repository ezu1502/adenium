#pragma once
#include <iostream>
#include <string>

namespace rosetools{
    void runtime_error(const std::string& error_message);
    void invalid_argument(const std::string& error_message);
}