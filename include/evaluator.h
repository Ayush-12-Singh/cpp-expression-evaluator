#ifndef EVALUATOR_H
#define EVALUATOR_H

#include <string>
#include <unordered_map>
#include <vector>

#include "parser.h"
#include "tokenizer.h"

/**
 * @brief Evaluates infix expressions, postfix RPN, functions, constants, and variables.
 */
class Evaluator {
public:
    Evaluator();

    double evaluate(const std::string& expr);
    double evaluatePostfix(const std::vector<Token>& postfix) const;

    bool hasAns() const;
    double getAns() const;
    const std::unordered_map<std::string, double>& getVariables() const;
    void clearVariables();

private:
    Tokenizer tokenizer_;
    Parser parser_;
    std::unordered_map<std::string, double> variables_;
    double ans_;
    bool hasAns_;

    double resolveVariable(const std::string& name) const;
    static double applyOperator(const std::string& op, double lhs, double rhs);
    static double applyFunction(const std::string& func, double arg);
    static bool isReservedIdentifier(const std::string& name);
};

#endif
