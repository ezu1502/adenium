#include <vector>
#include <cstddef>
#include <cctype>

#include <compiler/lexer.hpp>
#include <rosetools/rosetools.hpp>
#include <compiler/vocab.hpp>

const std::size_t INDENT_SIZE = rosetools::constants::INDENT_SIZE;

void Lexer::advance(){
    this->cursor++;
    this->column++;
}

void Lexer::break_line(){
    this->line++;
    this->column = 1;
}

bool Lexer::is_at_end() const {
    return this->cursor >= this->len;
}

char Lexer::current() const{
    return this->is_at_end() ? '\0' : this->source[this->cursor];
}

void Lexer::emplace_token(TokenType type, std::string value){
    this->tokens.emplace_back(type, value, this->line, this->column);
}

std::vector<Token> Lexer::tokenize(){
    this->tokens.clear();
    this->cursor = 0;
    this->line = 1;
    this->column = 1;

    bool beginning_of_line = true;

    std::vector<int> indentation_stack = {0};

    auto unchar = [](char c) {
        return static_cast<unsigned char>(c);
    };
    
    while(!this->is_at_end()){
        if (beginning_of_line){ // lógica de indentação
            int spaces = 0;
            
            while (current() == ' ' || current() == '\t'){ // Consome os espaços
                spaces += current() == ' ' ? 1 : INDENT_SIZE;
                this->advance();
            }

            if (spaces % INDENT_SIZE != 0){ // Proíbe indentações não múltiplas de 4
                rosetools::runtime_error("Indentation must be multiple of 4"); // Depois deixar o erro mais elaborado
            }

            if (spaces > INDENT_SIZE + indentation_stack.back()){ // Proíbe mais de uma indentação por vez
                rosetools::runtime_error("Unexpected indentation"); // Depois deixar o erro mais elaborado
            }

            if (spaces > indentation_stack.back()){ // Detecta indents
                indentation_stack.push_back(spaces);
                this->emplace_token(TokenType::INDENT, "indent");
            }
            
            else if (spaces < indentation_stack.back()){ // Detecta Dedents
                while (spaces < indentation_stack.back()){ 
                    indentation_stack.pop_back();
                    this->emplace_token(TokenType::DEDENT, "dedent");
                }
                if (spaces != indentation_stack.back()){ 
                    rosetools::runtime_error("Inconsistent indentation");
                }
            }
            
            beginning_of_line = false;
            continue;
        }

        if (current() == '\n'){ // Detecta quebra de linha
            this->emplace_token(TokenType::NEWLINE, "\\n");

            beginning_of_line = true;
    
            advance();
            break_line();
            
            continue;
        }

        while (current() == ' '){ // Ignora espaços
            advance();
        }
        
        std::size_t start = this->cursor;
        std::size_t start_column = this->column;

        bool has_number = false;
        bool has_alpha = false;

        // TODO Melhorar reconhecimento de números, permitir 3.14, 1e5 e 0xFF
        // TODO Pensar em como fazer para colocar literais que nem C++, tipo 3_Hz  

        while (std::isalnum(unchar(this->current())) || this->current() == '_'){ // Consome alfanuméricos e underline
            if (std::isdigit(unchar(this->current()))){
                has_number = true;
            }
            if (std::isalpha(unchar(this->current()))){
                has_alpha = true;
            }
            advance();
        }

        std::string value = this->source.substr(start, this->cursor - start);

        if (KEYWORDS.contains(value)){ // Detecta keyword
            this->tokens.emplace_back(TokenType::KEYWORD, value, this->line, start_column);
            continue;
        }

        if (has_alpha){ // Detectou identifier
            this->tokens.emplace_back(TokenType::IDENTIFIER, value, this->line, start_column);
            continue;
        }

        else if (has_number){ // Detectou number
            this->tokens.emplace_back(TokenType::NUMBER, value, this->line, start_column);
            continue;
        }
        
    }

    while (indentation_stack.back() != 0){
        this->emplace_token(TokenType::DEDENT, "dedent");
        indentation_stack.pop_back();
    }
}