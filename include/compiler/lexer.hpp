#pragma once

#include <string>
#include <utility>
#include <vector>
#include <cstddef>

enum class TokenType {
    KEYWORD,
    NUMBER,
    IDENTIFIER,
    OPERATOR,
    INDENT,
    DEDENT,
    NEWLINE,
    DELIMITER,
    STRING,
    END
};

struct Token {
    Token(TokenType t, std::string v, std::size_t line, std::size_t column)
        : type(t), value(std::move(v)), line(line), column(column) {}

    TokenType type;
    std::string value;

    std::size_t line;
    std::size_t column;

};

class Lexer {
public:
    Lexer(const std::string& source) : source(source) {}

    std::vector<Token> tokenize();
private:
    const std::string source;

    std::vector<Token> tokens; 

    std::size_t cursor = 0;
    std::size_t line = 1;
    std::size_t column = 1;
    const std::size_t len = source.size();


    bool is_at_end() const;
    char current() const;

    void advance();
    void break_line();

    void emplace_token(TokenType type, std::string value);
};