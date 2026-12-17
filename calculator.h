#pragma once

#include "lexer.h"
#include <cstddef>
#include <vector>

class Calculator {
private:
    std::vector<Token> tokens;
    std::size_t pos = 0;

    Token current();
    void forward();
    double factor();
    double term();
    double expression();

public:
    double calculate(const std::vector<Token>& tokenList);
};
