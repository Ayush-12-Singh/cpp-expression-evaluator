#include "tokenizer.h"

#include <cctype>
#include <stdexcept>

std::vector<Token> Tokenizer::tokenize(const std::string& expr) const {
    std::vector<Token> tokens;
    std::size_t i = 0;

    while (i < expr.size()) {
        char ch = expr[i];
        unsigned char uch = static_cast<unsigned char>(ch);

        if (std::isspace(uch)) {
            ++i;
            continue;
        }

        if (ch == '(') {
            tokens.emplace_back(TokenType::LEFT_PAREN, "(");
            ++i;
            continue;
        }
        if (ch == ')') {
            tokens.emplace_back(TokenType::RIGHT_PAREN, ")");
            ++i;
            continue;
        }

        if (ch == '=') {
            tokens.emplace_back(TokenType::ASSIGN, "=");
            ++i;
            continue;
        }

        if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^' || ch == '%') {
            tokens.emplace_back(TokenType::OPERATOR, std::string(1, ch));
            ++i;
            continue;
        }

        if (std::isdigit(uch) || ch == '.') {
            std::size_t start = i;
            bool hasDot = false;
            bool hasDigit = false;

            while (i < expr.size()) {
                char cur = expr[i];
                unsigned char ucur = static_cast<unsigned char>(cur);

                if (std::isdigit(ucur)) {
                    hasDigit = true;
                    ++i;
                } else if (cur == '.') {
                    if (hasDot) {
                        throw std::runtime_error("Malformed decimal: multiple '.' in number");
                    }
                    hasDot = true;
                    ++i;
                } else {
                    break;
                }
            }

            if (!hasDigit) {
                throw std::runtime_error("Malformed decimal: standalone '.'");
            }

            tokens.emplace_back(TokenType::NUMBER, expr.substr(start, i - start));
            continue;
        }

        if (std::isalpha(uch) || ch == '_') {
            std::size_t start = i;
            ++i;
            while (i < expr.size()) {
                char cur = expr[i];
                unsigned char ucur = static_cast<unsigned char>(cur);
                if (std::isalnum(ucur) || cur == '_') {
                    ++i;
                } else {
                    break;
                }
            }
            tokens.emplace_back(TokenType::IDENTIFIER, expr.substr(start, i - start));
            continue;
        }

        throw std::runtime_error(std::string("Invalid character: '") + ch + "'");
    }

    return tokens;
}

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::NUMBER:
            return "NUMBER";
        case TokenType::OPERATOR:
            return "OPERATOR";
        case TokenType::UNARY_MINUS:
            return "UNARY_MINUS";
        case TokenType::UNARY_PLUS:
            return "UNARY_PLUS";
        case TokenType::IDENTIFIER:
            return "IDENTIFIER";
        case TokenType::FUNCTION:
            return "FUNCTION";
        case TokenType::VARIABLE:
            return "VARIABLE";
        case TokenType::ASSIGN:
            return "ASSIGN";
        case TokenType::LEFT_PAREN:
            return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN:
            return "RIGHT_PAREN";
    }
    return "UNKNOWN";
}
