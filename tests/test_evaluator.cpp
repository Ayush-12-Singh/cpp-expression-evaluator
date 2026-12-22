#include <cmath>
#include <cstdio>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "evaluator.h"
#include "history.h"
#include "parser.h"
#include "tokenizer.h"

namespace {

int gTestsRun = 0;
int gTestsFailed = 0;

void assertNear(const std::string& label, double actual, double expected, double eps = 1e-9) {
    ++gTestsRun;
    if (std::fabs(actual - expected) > eps) {
        ++gTestsFailed;
        std::cerr << "[FAIL] " << label << ": expected " << expected
                  << ", got " << actual << "\n";
    }
}

void assertTrue(const std::string& label, bool condition) {
    ++gTestsRun;
    if (!condition) {
        ++gTestsFailed;
        std::cerr << "[FAIL] " << label << "\n";
    }
}

template <typename Func>
void assertThrows(const std::string& label, Func fn) {
    ++gTestsRun;
    try {
        fn();
        ++gTestsFailed;
        std::cerr << "[FAIL] " << label << ": expected exception, none thrown\n";
    } catch (const std::exception&) {
        // Expected
    }
}

void testTokenizer() {
    Tokenizer tok;
    std::vector<Token> tokens = tok.tokenize("12.5 + sin(x) * (2 - 1)");
    assertTrue("Token count", tokens.size() == 12);
    assertTrue("Token 0 is NUMBER", tokens[0].type == TokenType::NUMBER && tokens[0].value == "12.5");
    assertTrue("Token 2 is IDENTIFIER sin", tokens[2].type == TokenType::IDENTIFIER && tokens[2].value == "sin");
    assertTrue("Token 4 is IDENTIFIER x", tokens[4].type == TokenType::IDENTIFIER && tokens[4].value == "x");

    assertThrows("Multiple dots rejected", [&]() { tok.tokenize("3.14.15"); });
    assertThrows("Standalone dot rejected", [&]() { tok.tokenize("1 + ."); });
    assertThrows("Invalid char rejected", [&]() { tok.tokenize("2 + @"); });
}

void testArithmeticAndPrecedence() {
    Evaluator eval;
    assertNear("Basic precedence", eval.evaluate("3 + 4 * 2"), 11.0);
    assertNear("Parentheses", eval.evaluate("(3 + 4) * 2"), 14.0);
    assertNear("Decimal math", eval.evaluate("12.5 + 4 * (2 - 1)"), 16.5);
    assertNear("Leading dot decimal", eval.evaluate(".5 + 1.5"), 2.0);
    assertNear("Right-associative exponent", eval.evaluate("2 ^ 3 ^ 2"), 512.0);
    assertNear("Modulo", eval.evaluate("10 % 3"), 1.0);
}

void testUnaryMinus() {
    Evaluator eval;
    assertNear("Simple unary minus", eval.evaluate("-5 + 2"), -3.0);
    assertNear("Unary minus on parens", eval.evaluate("-(2 + 3)"), -5.0);
    assertNear("Unary minus after binary op", eval.evaluate("2 * -3"), -6.0);
    assertNear("Double unary minus", eval.evaluate("--5"), 5.0);
    assertNear("Unary minus vs exponent (-2^2)", eval.evaluate("-2^2"), -4.0);
    assertNear("Exponent of negative (2^-2)", eval.evaluate("2^-2"), 0.25);
    assertNear("Unary plus", eval.evaluate("+7 - 2"), 5.0);
}

void testScientificFunctionsAndConstants() {
    Evaluator eval;
    assertNear("sin(pi / 2)", eval.evaluate("sin(pi / 2)"), 1.0);
    assertNear("cos(0)", eval.evaluate("cos(0)"), 1.0);
    assertNear("tan(0)", eval.evaluate("tan(0)"), 0.0);
    assertNear("sqrt(81)", eval.evaluate("sqrt(81)"), 9.0);
    assertNear("log(e)", eval.evaluate("log(e)"), 1.0);
    assertNear("ln(e^2)", eval.evaluate("ln(e^2)"), 2.0);
    assertNear("log10(1000)", eval.evaluate("log10(1000)"), 3.0);
    assertNear("abs(-42.5)", eval.evaluate("abs(-42.5)"), 42.5);
    assertNear("exp(0)", eval.evaluate("exp(0)"), 1.0);
    assertNear("floor(3.9)", eval.evaluate("floor(3.9)"), 3.0);
    assertNear("ceil(3.1)", eval.evaluate("ceil(3.1)"), 4.0);
    assertNear("-sin(pi / 2)", eval.evaluate("-sin(pi / 2)"), -1.0);
}

void testVariablesAndAns() {
    Evaluator eval;
    assertThrows("ans before first eval", [&]() { eval.evaluate("ans + 1"); });

    assertNear("First eval sets ans", eval.evaluate("10 + 5"), 15.0);
    assertNear("Use ans", eval.evaluate("ans * 2"), 30.0);

    assertNear("Variable assignment", eval.evaluate("x = 3 + 4"), 7.0);
    assertNear("Use variable", eval.evaluate("x ^ 2 + 1"), 50.0);
    assertNear("Assign using existing var", eval.evaluate("y = sqrt(x * 7)"), 7.0);
    assertTrue("Variables map size", eval.getVariables().size() == 2);

    assertThrows("Cannot assign pi", [&]() { eval.evaluate("pi = 3"); });
    assertThrows("Cannot assign e", [&]() { eval.evaluate("e = 2"); });
    assertThrows("Cannot assign ans", [&]() { eval.evaluate("ans = 10"); });
    assertThrows("Cannot assign function name", [&]() { eval.evaluate("sin = 1"); });
    assertThrows("Undefined variable", [&]() { eval.evaluate("unknown_var + 1"); });

    eval.clearVariables();
    assertTrue("Cleared variables empty", eval.getVariables().empty());
    assertTrue("Cleared ans unset", !eval.hasAns());
}

void testErrorHandling() {
    Evaluator eval;
    assertThrows("Division by zero", [&]() { eval.evaluate("10 / (5 - 5)"); });
    assertThrows("Modulo by zero", [&]() { eval.evaluate("10 % 0"); });
    assertThrows("Sqrt negative", [&]() { eval.evaluate("sqrt(-4)"); });
    assertThrows("Log zero", [&]() { eval.evaluate("log(0)"); });
    assertThrows("Log negative", [&]() { eval.evaluate("log10(-2)"); });
    assertThrows("Mismatched left paren", [&]() { eval.evaluate("(1 + 2"); });
    assertThrows("Mismatched right paren", [&]() { eval.evaluate("1 + 2)"); });
    assertThrows("Empty parens", [&]() { eval.evaluate("()"); });
    assertThrows("Empty function parens", [&]() { eval.evaluate("sin()"); });
    assertThrows("Missing operand at end", [&]() { eval.evaluate("3 +"); });
    assertThrows("Missing operator", [&]() { eval.evaluate("2 (3 + 4)"); });
    assertThrows("Adjacent numbers", [&]() { eval.evaluate("2 3"); });
    assertThrows("Unknown function", [&]() { eval.evaluate("foo(2)"); });
    assertThrows("Invalid assignment", [&]() { eval.evaluate("2 = x"); });
}

void testHistoryManager() {
    const std::string tempPath = "test_history_tmp.txt";
    std::remove(tempPath.c_str());

    {
        HistoryManager hist(tempPath);
        assertTrue("Initially empty", hist.getEntries().empty());
        hist.addEntry("2 + 3", 5.0);
        hist.addEntry("sqrt(16)", 4.0);
        assertTrue("Two entries stored", hist.getEntries().size() == 2);
    }

    {
        HistoryManager reloaded(tempPath);
        assertTrue("Reloaded two entries", reloaded.getEntries().size() == 2);
        assertTrue("Entry 0 formatted", reloaded.getEntries()[0] == "2 + 3 = 5");
        reloaded.clear();
        assertTrue("Cleared entries empty", reloaded.getEntries().empty());
    }

    {
        HistoryManager afterClear(tempPath);
        assertTrue("Still empty after reload", afterClear.getEntries().empty());
    }

    std::remove(tempPath.c_str());
}

} // namespace

int main() {
    testTokenizer();
    testArithmeticAndPrecedence();
    testUnaryMinus();
    testScientificFunctionsAndConstants();
    testVariablesAndAns();
    testErrorHandling();
    testHistoryManager();

    std::cout << "Ran " << gTestsRun << " assertions, " << gTestsFailed << " failed.\n";
    return gTestsFailed == 0 ? 0 : 1;
}
