#include "calculator.h"
#include <stdexcept>

Token Calculator::current() {return tokens.at(pos);}
void Calculator::forward() {if (current().type != TokenType::TokenType_END){++pos;}}

//Level 3: Number and parentheses
double Calculator::factor() {
    Token t = current();

    if (t.type == TokenType::TokenType_PLUS) {
        forward();
        return factor();
    }

    if (t.type == TokenType::TokenType_MINUS) {
        forward();
        return -factor();
    }

    if (t.type == TokenType::TokenType_NUMBER) {
        forward();
        return t.value;
    }
    if (t.type == TokenType::TokenType_LPAR) {
        forward();                      //Consume '('
        double result = expression();   //Calculate everything inside the parentheses
        if(current().type != TokenType::TokenType_RPAR) {
            throw std::runtime_error("Closing parenthesis required ')'.");
        }
        forward();                      //Consume ')'
        return result;
    }
    throw std::runtime_error("Unexpectd syntax error.");
}

//Level 2: Multiplications and divisions
double Calculator::term() {
    double result = factor();
    while (current().type == TokenType::TokenType_MULTIPLIES || current().type == TokenType::TokenType_DIVIDE) {
        TokenType op = current().type;
        forward();
        double right = factor();
        if (op == TokenType::TokenType_MULTIPLIES) result *= right;
        else {
            if (right == 0) throw std::runtime_error("Division by zero.");
            result /= right;
        }
    }
    return result;
}

//Level 1: Addition and subtraction
double Calculator::expression() {
    double result = term();
    while (current().type == TokenType::TokenType_PLUS || current().type == TokenType::TokenType_MINUS) {
        TokenType op = current().type;
        forward();
        double right = term();
        if (op == TokenType::TokenType_PLUS) result += right;
        else result -= right;
    }
    return result;
}

double Calculator::calculate(const std::vector<Token>& tokenList) {
    if (tokenList.empty()) {
        throw std::runtime_error("Token list cannot be empty.");
    }
    if (tokenList.back().type != TokenType::TokenType_END) {
        throw std::runtime_error("Missing END token.");
    }

    for (std::size_t i = 0; i < tokenList.size() - 1; ++i) {
        if (tokenList[i].type == TokenType::TokenType_END) {
            throw std::runtime_error("END token must be the last token.");
        }
    }

    tokens = tokenList;
    pos = 0;

    double rest = expression();

    if (current().type != TokenType::TokenType_END) {
        throw std::runtime_error("Unprocessed text remained at the end.");
    }

    return rest;
}

