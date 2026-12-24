#include <algorithm>
#include <vector>
#include <cstddef>
#include <cctype>
#include <unordered_set>

#include <compiler/lexer.hpp>
#include <rosetools/rosetools.hpp>
#include <compiler/vocab.hpp>

const std::size_t INDENT_SIZE = rosetools::constants::INDENT_SIZE;

unsigned char unchar(char c) {
    return static_cast<unsigned char>(c);
}

bool could_start_identifier(char c){
    return std::isalnum(unchar(c)) || c == '_';
}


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



char Lexer::peek(int offset) const {
    if (offset == 0){
        offset = 1;
    }

    std::ptrdiff_t peek_cursor = static_cast<std::ptrdiff_t>(this->cursor) + offset;

    return peek_cursor < 0
        ? '\0'
        : peek_cursor >= static_cast<std::ptrdiff_t>(this->len)
            ? '\0'
            : this->source[static_cast<std::size_t>(peek_cursor)];
}

void Lexer::emplace_token_here(TokenType type, std::string value){
    this->tokens.emplace_back(type, value, this->line, this->column);
}


void Lexer::scan_indentation(bool& beginning_of_line, std::vector<int>& indentation_stack){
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
        this->emplace_token_here(TokenType::INDENT, "indent");
    }
    
    else if (spaces < indentation_stack.back()){ // Detecta Dedents
        while (spaces < indentation_stack.back()){ 
            indentation_stack.pop_back();
            this->emplace_token_here(TokenType::DEDENT, "dedent");
        }
        if (spaces != indentation_stack.back()){ 
            rosetools::runtime_error("Inconsistent indentation");
        }
    }
    
    beginning_of_line = false;
}

void Lexer::scan_number(){ // Consome quaisquer números e já coloca em this->tokens
    std::size_t start = this->cursor; 
    std::size_t start_column = this->column; 

    auto consume_digits = [this](){
        while (std::isdigit(unchar(this->current()))){
            this->advance();
        }
    };

    if (current() == '0' && std::tolower(unchar(this->peek())) == 'x'){ // Verificação hexadecimal
        advance(); // Consome o 0
        advance(); // Consome o x

        while ( // 0-9 e A-z
            (current() >= '0' && current() <= '9') ||
            (current() >= 'a' && current() <= 'f') ||
            (current() >= 'A' && current() <= 'F')
        ) { // Consome os caracteres do hexadecimal
            advance();
        }

        if (could_start_identifier(current())){ // Impede algo como 0xFFFFz
            rosetools::runtime_error("Invalid number token");
        }

        std::string value = this->source.substr(start, this->cursor - start);
        
        if (value.size() <= 2){ // Impede 0x
            rosetools::runtime_error("Invalid hexadecimal number"); // Depois checar número grande demais
        } 

        this->tokens.emplace_back(TokenType::NUMBER, value, this->line, start_column);
    }

    else if (std::isdigit(unchar(current()))){ // Decimais e expoentes
        consume_digits(); // Consome todos os números 

        if (current() == '.'){ // Detectando pontos para decimais
            advance();
        }
        
        consume_digits(); // Consome de novo caso o ponto tenha interrompido

        if (current() == 'e' || current() == 'E'){ // Detecta expoentes
            advance();

            if (current() == '+' || current() == '-'){
                advance();
            }

            if (!std::isdigit(unchar(current()))) {
                rosetools::runtime_error("Invalid scientific notation number!");
            }

            consume_digits();
        }

        if (could_start_identifier(current()) || current() == '.'){ // Impede 100x
            rosetools::runtime_error("Invalid number!");
        }

        std::string value = this->source.substr(start, this->cursor - start);
        this->tokens.emplace_back(TokenType::NUMBER, value, this->line, start_column);
    }

    else {
        rosetools::runtime_error("Invalid number!");
    }
}

void Lexer::scan_identifier(){
    // Não daria para ser digit o primeiro porque tokenize() delega para scan_number()

    std::size_t start = this->cursor;
    std::size_t start_column = this->column;

    while (could_start_identifier(current())){
        advance();
    }

    std::string value = this->source.substr(start, this->cursor - start);

    TokenType type = KEYWORDS.contains(value)
        ? TokenType::KEYWORD
        : TokenType::IDENTIFIER;

    this->tokens.emplace_back(type, value, this->line, start_column);
}


void Lexer::scan_operator(){
    
}

std::vector<Token> Lexer::tokenize(){
    this->tokens.clear();
    this->cursor = 0;
    this->line = 1;
    this->column = 1;

    bool beginning_of_line = true;

    std::vector<int> indentation_stack = {0};

    
    while(!this->is_at_end()){
        if (beginning_of_line){ // lógica de indentação
            this->scan_indentation(beginning_of_line, indentation_stack);
            continue;
        }

        if (current() == '\n'){ // Detecta quebra de linha
            this->emplace_token_here(TokenType::NEWLINE, "\\n");

            beginning_of_line = true;
    
            advance();
            break_line();
            
            continue;
        }

        while (current() == ' '){ // Ignora espaços
            advance();
        }
        
        // Melhorar reconhecimento de números, permitir 3.14, 1e5 e 0xFF

        if (std::isdigit(unchar(this->current()))){ // Primeiro caractere é numérico
            this->scan_number(); // Detecta número
            continue;
        }

        else if (could_start_identifier(current())){
            this->scan_identifier();
            continue;
        }
        
    }

    while (indentation_stack.back() != 0){ // Termina as dedentações depois que os tokens acabaram
        this->emplace_token_here(TokenType::DEDENT, "dedent");
        indentation_stack.pop_back();
    }

    this->emplace_token_here(TokenType::END, "end"); // Fim do arquivo
}