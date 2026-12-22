#include "parser.h"

#include <stack>
#include <stdexcept>

int Parser::precedence(const Token& token) {
    if (token.type == TokenType::UNARY_MINUS || token.type == TokenType::UNARY_PLUS) {
        return 3;
    }
    if (token.type == TokenType::OPERATOR) {
        if (token.value == "^") return 4;
        if (token.value == "*" || token.value == "/" || token.value == "%") return 2;
        if (token.value == "+" || token.value == "-") return 1;
    }
    return 0;
}

bool Parser::isRightAssociative(const Token& token) {
    if (token.type == TokenType::UNARY_MINUS || token.type == TokenType::UNARY_PLUS) {
        return true;
    }
    return token.type == TokenType::OPERATOR && token.value == "^";
}

std::vector<Token> Parser::toPostfix(const std::vector<Token>& tokens) const {
    if (tokens.empty()) {
        throw std::runtime_error("Empty expression");
    }

    std::vector<Token> output;
    std::stack<Token> opStack;
    bool expectOperand = true;

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const Token& tok = tokens[i];

        if (tok.type == TokenType::ASSIGN) {
            throw std::runtime_error("Unexpected '=' inside expression");
        }

        if (tok.type == TokenType::NUMBER) {
            if (!expectOperand) {
                throw std::runtime_error("Expected operator before '" + tok.value + "'");
            }
            output.push_back(tok);
            expectOperand = false;
            continue;
        }

        if (tok.type == TokenType::IDENTIFIER) {
            if (!expectOperand) {
                throw std::runtime_error("Expected operator before '" + tok.value + "'");
            }
            bool isFunctionCall =
                (i + 1 < tokens.size() && tokens[i + 1].type == TokenType::LEFT_PAREN);
            if (isFunctionCall) {
                opStack.push(Token(TokenType::FUNCTION, tok.value));
                expectOperand = true;
            } else {
                output.push_back(Token(TokenType::VARIABLE, tok.value));
                expectOperand = false;
            }
            continue;
        }

        if (tok.type == TokenType::LEFT_PAREN) {
            if (!expectOperand) {
                throw std::runtime_error("Expected operator before '('");
            }
            opStack.push(tok);
            expectOperand = true;
            continue;
        }

        if (tok.type == TokenType::RIGHT_PAREN) {
            if (expectOperand) {
                throw std::runtime_error("Missing operand before ')'");
            }
            while (!opStack.empty() && opStack.top().type != TokenType::LEFT_PAREN) {
                output.push_back(opStack.top());
                opStack.pop();
            }
            if (opStack.empty()) {
                throw std::runtime_error("Mismatched parentheses: unexpected ')'");
            }
            opStack.pop(); // Discard '('

            if (!opStack.empty() && opStack.top().type == TokenType::FUNCTION) {
                output.push_back(opStack.top());
                opStack.pop();
            }
            expectOperand = false;
            continue;
        }

        if (tok.type == TokenType::OPERATOR) {
            if (expectOperand) {
                if (tok.value == "-") {
                    opStack.push(Token(TokenType::UNARY_MINUS, "u-"));
                    continue;
                }
                if (tok.value == "+") {
                    opStack.push(Token(TokenType::UNARY_PLUS, "u+"));
                    continue;
                }
                throw std::runtime_error("Unexpected operator '" + tok.value + "'");
            }

            int curPrec = precedence(tok);
            bool rightAssoc = isRightAssociative(tok);

            while (!opStack.empty() && opStack.top().type != TokenType::LEFT_PAREN) {
                int topPrec = precedence(opStack.top());
                if ((!rightAssoc && curPrec <= topPrec) ||
                    (rightAssoc && curPrec < topPrec)) {
                    output.push_back(opStack.top());
                    opStack.pop();
                } else {
                    break;
                }
            }

            opStack.push(tok);
            expectOperand = true;
            continue;
        }
    }

    if (expectOperand) {
        throw std::runtime_error("Unexpected end of expression: missing operand");
    }

    while (!opStack.empty()) {
        if (opStack.top().type == TokenType::LEFT_PAREN) {
            throw std::runtime_error("Mismatched parentheses: missing ')'");
        }
        output.push_back(opStack.top());
        opStack.pop();
    }

    return output;
}
