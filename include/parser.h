#ifndef PARSER_H
#define PARSER_H

#include <vector>

#include "tokenizer.h"

/**
 * @brief Converts infix Token sequences into postfix (RPN) using Shunting-Yard.
 */
class Parser {
public:
    std::vector<Token> toPostfix(const std::vector<Token>& tokens) const;

private:
    static int precedence(const Token& token);
    static bool isRightAssociative(const Token& token);
};

#endif
