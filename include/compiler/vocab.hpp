#pragma once
#include <unordered_set>
#include <string>

inline const std::unordered_set<std::string> KEYWORDS = {
    "int", "float", "str", "bool", "list", "dict", "set",
    "def", "function", "void", "class", "struct", "private", "const",
    "if", "elif", "else", "for", "while", "try", "except", "import", "match", "switch", "case",
    "yield", "return", "async", "raise", "break", "continue", "pass",
    "and", "or", "not", "del",
    "True", "False", "Null"
};

inline const std::unordered_set<std::string> SOFT_KEYWORDS = {
    "each"
};
inline const std::unordered_set<std::string> OPERATORS = {
    "+", "-", "*", "/", "//", "%", "**",
    "=", "==", "!=", "<", ">", "<=", ">=",
    "<<", ">>", "<<=", ">>=",
    "+=", "-=", "*=", "/=", "//=", "%=",
    "@", "@=",
    "&", "|", "^", "~",
    "&&", "||", "!",
    "?", "??", "??=",
    "->",
    "++", "--"
};

inline const std::unordered_set<std::string> DELIMITERS = {
    "(", ")", "[", "]", "{", "}",
    ";", ":", ",", ".", "::"
};