#include "calculator.h"
#include "lexer.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    const char* reportPath = "test_results.txt";
    // Replace the previous report on each run.
    std::ofstream report(reportPath, std::ios::out | std::ios::trunc);
    if (!report) {
        std::cerr << "Error: could not open " << reportPath << " for writing.\n";
        return 1;
    }

    Calculator calc;
    int failures = 0;

    auto expectError = [&](const char* name,
                           const std::vector<Token>& tokens) {
        try {
            calc.calculate(tokens);
            report << "FAILED: " << name << " was accepted.\n";
            ++failures;
        } catch (const std::runtime_error& e) {
            report << "OK: " << name << " -> " << e.what() << '\n';
        }
    };

    expectError("Empty vector", {});

    expectError("No END", {
        {TokenType::TokenType_NUMBER, 3}
    });

    expectError("END in the middle", {
        {TokenType::TokenType_END, 0},
        {TokenType::TokenType_NUMBER, 3},
        {TokenType::TokenType_END, 0}
    });

    expectError("Empty expression", {
        {TokenType::TokenType_END, 0}
    });

    expectError("Signal without an operator and without an END", {
        {TokenType::TokenType_MINUS, 0}
    });

    expectError("Repeated END", {
        {TokenType::TokenType_END, 0},
        {TokenType::TokenType_END, 0}
    });

    // Exercise the complete path: input text -> lexer -> calculator.
    auto expectResult = [&](const char* expression, double expected) {
        try {
            const double result = calc.calculate(tokenizer(expression));
            // Use a tolerance because decimal arithmetic uses floating point.
            const double tolerance = 1e-12 * std::max(1.0, std::abs(expected));
            if (std::isfinite(result) && std::abs(result - expected) <= tolerance) {
                report << "OK: " << expression << " = " << result << '\n';
            } else {
                report << "FAILED: " << expression << " expected " << expected << ", got " << result << '\n';
                ++failures;
            }
        } catch (const std::exception& e) {
            report << "FAILED: " << expression << " -> " << e.what() << '\n';
            ++failures;
        }
    };

    struct ValidCase {
        const char* expression;
        double expected;
    };

    const ValidCase validCases[] = {
        {"0", 0},
        {"42", 42},
        {"3+5*2", 13},
        {"2+3*4-8/2", 10},
        {"8/4/2", 1},
        {"3-5-2", -4},
        {"(3+5)*2", 16},
        {"2*(3+(4*5))", 46},
        {"((7))", 7},
        {"-3+5", 2},
        {"+3", 3},
        {"3*-2", -6},
        {"3--2", 5},
        {"--3", 3},
        {"-(3+2)", -5},
        {"8/-2", -4},
        {".5+5.", 5.5},
        {"-1.25*2", -2.5},
        {"0.1+0.2", 0.3},
        {"  3 +\t5 * 2\n", 13}
    };

    for (const auto& test : validCases) {
        expectResult(test.expression, test.expected);
    }

    auto expectExpressionError = [&](const char* expression) {
        try {
            calc.calculate(tokenizer(expression));
            report << "FAILED: [" << expression << "] was accepted.\n";
            ++failures;
        } catch (const std::runtime_error& e) {
            report << "OK: rejected [" << expression << "] -> " << e.what() << '\n';
        } catch (const std::exception& e) {
            report << "FAILED: unexpected exception for [" << expression << "] -> " << e.what() << '\n';
            ++failures;
        }
    };

    const char* invalidExpressions[] = {
        "", " \t\n", ".", "1..2", "1.2.3+4",
        "(3+5", "3+5)", ")3+5(*2", "()",
        "3+", "*3", "3*/2", "-", "2 3", "2(3)",
        "1/0", "1/(2-2)", "1/-0", "3@2"
    };

    for (const char* expression : invalidExpressions) {
        expectExpressionError(expression);
        // Check that a failed parse does not leave stale calculator state.
        expectResult("2+3", 5);
    }

    // Confirm that the same calculator works after the errors occur.
    try {
        const double result = calc.calculate({
            {TokenType::TokenType_NUMBER, 3},
            {TokenType::TokenType_PLUS, 0},
            {TokenType::TokenType_NUMBER, 5},
            {TokenType::TokenType_END, 0}
        });

        if (result == 8) {
            report << "OK: valid expression = 8\n";
        } else {
            report << "FAILED: result other than 8.\n";
            ++failures;
        }
    } catch (const std::exception& e) {
        report << "FAILED: valid expression -> " << e.what() << '\n';
        ++failures;
    }

    report << "Failures: " << failures << '\n';
    report.close();
    if (!report) {
        std::cerr << "Error: could not save the complete report to " << reportPath << ".\n";
        return 1;
    }

    if (failures == 0) {
        std::cout << "All tests passed. Report: " << reportPath << '\n';
    } else {
        std::cout << failures << " Test(s) failed. Check " << reportPath << " for details.\n";
    }
    return failures == 0 ? 0 : 1;
}
