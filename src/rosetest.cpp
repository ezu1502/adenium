#include <compiler/lexer.hpp>
#include <compiler/file.hpp>

#include <string>
#include <iostream>

int main(){
    std::string source = read_adenium_file("code.adn");

    Lexer lexer(source);

    lexer.tokenize().print_tokens();
}