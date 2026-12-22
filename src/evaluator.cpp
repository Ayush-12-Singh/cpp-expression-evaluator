#include "evaluator.h"

#include <cmath>
#include <stack>
#include <stdexcept>

namespace {
const double kPi = 3.14159265358979323846;
const double kEuler = 2.71828182845904523536;
} // namespace

Evaluator::Evaluator() : ans_(0.0), hasAns_(false) {}

bool Evaluator::hasAns() const {
    return hasAns_;
}

double Evaluator::getAns() const {
    return ans_;
}

const std::unordered_map<std::string, double>& Evaluator::getVariables() const {
    return variables_;
}

void Evaluator::clearVariables() {
    variables_.clear();
    ans_ = 0.0;
    hasAns_ = false;
}

bool Evaluator::isReservedIdentifier(const std::string& name) {
    return name == "pi" || name == "e" || name == "ans" ||
           name == "sin" || name == "cos" || name == "tan" ||
           name == "sqrt" || name == "log" || name == "log10" ||
           name == "ln" || name == "abs" || name == "exp" ||
           name == "floor" || name == "ceil";
}

double Evaluator::resolveVariable(const std::string& name) const {
    if (name == "pi") return kPi;
    if (name == "e") return kEuler;
    if (name == "ans") {
        if (!hasAns_) {
            throw std::runtime_error("'ans' is not set yet");
        }
        return ans_;
    }

    std::unordered_map<std::string, double>::const_iterator it = variables_.find(name);
    if (it != variables_.end()) {
        return it->second;
    }

    throw std::runtime_error("Undefined variable: '" + name + "'");
}

double Evaluator::applyOperator(const std::string& op, double lhs, double rhs) {
    if (op == "+") return lhs + rhs;
    if (op == "-") return lhs - rhs;
    if (op == "*") return lhs * rhs;
    if (op == "/") {
        if (rhs == 0.0) {
            throw std::runtime_error("Division by zero");
        }
        return lhs / rhs;
    }
    if (op == "%") {
        if (rhs == 0.0) {
            throw std::runtime_error("Modulo by zero");
        }
        return std::fmod(lhs, rhs);
    }
    if (op == "^") {
        double result = std::pow(lhs, rhs);
        if (std::isnan(result) || std::isinf(result)) {
            throw std::runtime_error("Math domain/overflow error in power operation");
        }
        return result;
    }
    throw std::runtime_error("Unknown operator: '" + op + "'");
}

double Evaluator::applyFunction(const std::string& func, double arg) {
    if (func == "sin") return std::sin(arg);
    if (func == "cos") return std::cos(arg);
    if (func == "tan") return std::tan(arg);
    if (func == "sqrt") {
        if (arg < 0.0) {
            throw std::runtime_error("Domain error: sqrt of negative number");
        }
        return std::sqrt(arg);
    }
    if (func == "log" || func == "ln") {
        if (arg <= 0.0) {
            throw std::runtime_error("Domain error: logarithm of non-positive number");
        }
        return std::log(arg);
    }
    if (func == "log10") {
        if (arg <= 0.0) {
            throw std::runtime_error("Domain error: log10 of non-positive number");
        }
        return std::log10(arg);
    }
    if (func == "abs") return std::fabs(arg);
    if (func == "exp") {
        double result = std::exp(arg);
        if (std::isinf(result)) {
            throw std::runtime_error("Overflow error in exp()");
        }
        return result;
    }
    if (func == "floor") return std::floor(arg);
    if (func == "ceil") return std::ceil(arg);

    throw std::runtime_error("Unknown function: '" + func + "'");
}

double Evaluator::evaluatePostfix(const std::vector<Token>& postfix) const {
    std::stack<double> values;

    for (std::size_t i = 0; i < postfix.size(); ++i) {
        const Token& tok = postfix[i];

        if (tok.type == TokenType::NUMBER) {
            try {
                std::size_t processed = 0;
                double num = std::stod(tok.value, &processed);
                if (processed != tok.value.size() || std::isinf(num)) {
                    throw std::runtime_error("Invalid numeric literal: '" + tok.value + "'");
                }
                values.push(num);
            } catch (const std::out_of_range&) {
                throw std::runtime_error("Numeric literal out of range: '" + tok.value + "'");
            } catch (const std::invalid_argument&) {
                throw std::runtime_error("Invalid numeric literal: '" + tok.value + "'");
            }
            continue;
        }

        if (tok.type == TokenType::VARIABLE) {
            values.push(resolveVariable(tok.value));
            continue;
        }

        if (tok.type == TokenType::UNARY_MINUS) {
            if (values.empty()) {
                throw std::runtime_error("Invalid unary '-' expression");
            }
            double val = values.top();
            values.pop();
            values.push(-val);
            continue;
        }

        if (tok.type == TokenType::UNARY_PLUS) {
            if (values.empty()) {
                throw std::runtime_error("Invalid unary '+' expression");
            }
            continue;
        }

        if (tok.type == TokenType::FUNCTION) {
            if (values.empty()) {
                throw std::runtime_error("Missing argument for function '" + tok.value + "'");
            }
            double arg = values.top();
            values.pop();
            values.push(applyFunction(tok.value, arg));
            continue;
        }

        if (tok.type == TokenType::OPERATOR) {
            if (values.size() < 2) {
                throw std::runtime_error("Missing operand for operator '" + tok.value + "'");
            }
            double rhs = values.top();
            values.pop();
            double lhs = values.top();
            values.pop();
            values.push(applyOperator(tok.value, lhs, rhs));
            continue;
        }

        throw std::runtime_error("Unexpected token in evaluation");
    }

    if (values.size() != 1) {
        throw std::runtime_error("Malformed expression");
    }

    double result = values.top();
    if (result == 0.0) {
        result = 0.0; // Normalize -0.0 to 0.0
    }
    return result;
}

double Evaluator::evaluate(const std::string& expr) {
    std::vector<Token> tokens = tokenizer_.tokenize(expr);
    if (tokens.empty()) {
        throw std::runtime_error("Empty expression");
    }

    // Check for variable assignment: <identifier> = <expression>
    bool hasAssign = false;
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i].type == TokenType::ASSIGN) {
            hasAssign = true;
            break;
        }
    }

    if (hasAssign) {
        if (tokens.size() < 3 ||
            tokens[0].type != TokenType::IDENTIFIER ||
            tokens[1].type != TokenType::ASSIGN) {
            throw std::runtime_error("Invalid assignment syntax. Use: name = expression");
        }

        const std::string& varName = tokens[0].value;
        if (isReservedIdentifier(varName)) {
            throw std::runtime_error("Cannot assign to reserved identifier '" + varName + "'");
        }

        std::vector<Token> rhsTokens(tokens.begin() + 2, tokens.end());
        std::vector<Token> postfix = parser_.toPostfix(rhsTokens);
        double result = evaluatePostfix(postfix);

        variables_[varName] = result;
        ans_ = result;
        hasAns_ = true;
        return result;
    }

    std::vector<Token> postfix = parser_.toPostfix(tokens);
    double result = evaluatePostfix(postfix);
    ans_ = result;
    hasAns_ = true;
    return result;
}
