#pragma once

#include <string>
#include <utility>
#include <vector>

enum class TokenType {
    KEYWORD,
    IDENTIFIER,
    OPERATOR
};

struct Token {
    Token(TokenType t, std::string v) : type(t), value(std::move(v)) {}

    TokenType type;
    std::string value;
};

class Lexer {
public:
    Lexer(const std::string& source) : source(source) {}

    std::vector<Token> tokenize();
private:
    std::string source;
};