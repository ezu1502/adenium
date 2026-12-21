#include <stdexcept>
#include <string>
#include <iostream>

#include <rosetools/rosetools.hpp>

void rosetools::runtime_error(const std::string& error_message){
    std::cerr << "Runtime Error: " << error_message;
    throw std::runtime_error(error_message);
}

void rosetools::invalid_argument(const std::string& error_message){
    std::cerr << "Invalid Argument: " << error_message;
    throw std::invalid_argument(error_message);
}
