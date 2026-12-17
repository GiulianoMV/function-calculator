#include "calculator.h"
#include "lexer.h"
#include <exception>
#include <iostream>
#include <string>

int main() {
    Calculator calc;
    std::string user_input;

    std::cout << "******************** CALCULATOR ********************\n";
    std::cout << "Enter an expression (or 'exit'):\n";
    while (std::getline(std::cin, user_input)) {
        if (user_input == "exit") break;
        if (user_input.empty()) continue;

        try {
            auto tokens = tokenizer(user_input);
            double result = calc.calculate(tokens);
            std::cout << user_input << "=" << result << "\n\n";
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n\n";
        }
    }
    std::cout <<"*****************************************************\n";
    return 0;
}
