#pragma once

#include <string>
#include <vector>

enum class TokenType {
    TokenType_NUMBER,

    //Operators
    TokenType_PLUS,
    TokenType_MINUS,
    TokenType_MULTIPLIES,
    TokenType_DIVIDE,
    
    //Separators
    TokenType_LPAR,
    TokenType_RPAR,
    TokenType_END
};

struct Token {
    TokenType type;
    double value;
};

std::vector<Token> tokenizer(const std::string& text);
