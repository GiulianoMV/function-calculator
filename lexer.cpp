#include "lexer.h"

#include <vector>
#include <string>
#include <stdexcept>
#include <cctype>


std::vector<Token> tokenizer(const std::string& text) {
    std::vector<Token> tokens;
    size_t i = 0;

    while (i < text.length()) {
        char c = text[i];

        if (std::isspace(c)) {
            i++; //Ignore spaces
        } else if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            const size_t start = i;
            bool hasDot = false;
            bool hasDigit = false;

            while (i < text.size()) {
                const unsigned char ch = static_cast<unsigned char>(text[i]);

                if (std::isdigit(ch)) {
                    hasDigit = true;
                } else if (ch == '.') {
                    if (hasDot) {
                        throw std::runtime_error("Invalid number: multiple decimal points.");
                    }
                    hasDot = true;
                } else {
                    break;
                }

                ++i;
            }

            if (!hasDigit) {
                throw std::runtime_error("Invalid number: expectd a digit.");
            }

            const std::string number = text.substr(start, i - start);
            size_t consumed = 0;
            const double value = std::stod(number, &consumed);

            if (consumed != number.size()) {
                throw std::runtime_error("Invalid number: " + number);
            }

            tokens.push_back({TokenType::TokenType_NUMBER, value});
        } else {
            switch (c) {
            case '+': tokens.push_back({TokenType::TokenType_PLUS, 0}); break;
            case '-': tokens.push_back({TokenType::TokenType_MINUS, 0}); break;
            case '*': tokens.push_back({TokenType::TokenType_MULTIPLIES, 0}); break;
            case '/': tokens.push_back({TokenType::TokenType_DIVIDE, 0}); break;
            case ')': tokens.push_back({TokenType::TokenType_RPAR, 0}); break;
            case '(': tokens.push_back({TokenType::TokenType_LPAR, 0}); break;
            default:
                throw std::runtime_error(std::string("Invalid character: ") + c);
            }
            i++;
        }
    }
    tokens.push_back({TokenType::TokenType_END, 0});
    return tokens;
}