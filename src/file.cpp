#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>

#include <rosetools/rosetools.hpp>

std::string read_adenium_file(const std::filesystem::path& file_path){
    if (file_path.empty()){
        rosetools::invalid_argument("file_path cannot be empty!");
    }
    if (file_path.extension() != ".adn"){
        rosetools::invalid_argument("Path must be a .adn file!");
    }

    std::ifstream file(file_path);

    if (!file.is_open()){
        rosetools::runtime_error("Couldn't read file!");
    }

    std::stringstream buffer;

    buffer << file.rdbuf(); // file.rdbuf() lê o arquivo inteiro
    
    if (file.bad()){
        rosetools::runtime_error("Failed to read file!");
    }
    return buffer.str();
}