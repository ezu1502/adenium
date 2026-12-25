#pragma once

#include <string>
#include <cstddef>
#include <utility>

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
    COMMENT,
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


inline std::string token_type_name(TokenType type){
    switch (type){
        case TokenType::KEYWORD: return "KEYWORD";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::OPERATOR: return "OPERATOR";
        case TokenType::INDENT: return "INDENT";
        case TokenType::DEDENT: return "DEDENT";
        case TokenType::NEWLINE: return "NEWLINE";
        case TokenType::DELIMITER: return "DELIMITER";
        case TokenType::STRING: return "STRING";
        case TokenType::COMMENT: return "COMMENT";
        case TokenType::END: return "END";
    }

    return "UNKNOWN";
}