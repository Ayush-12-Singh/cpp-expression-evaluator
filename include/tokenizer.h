#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <string>
#include <vector>

enum class TokenType {
    NUMBER,
    OPERATOR,
    UNARY_MINUS,
    UNARY_PLUS,
    IDENTIFIER,
    FUNCTION,
    VARIABLE,
    ASSIGN,
    LEFT_PAREN,
    RIGHT_PAREN
};

struct Token {
    TokenType type;
    std::string value;

    Token(TokenType t, const std::string& v) : type(t), value(v) {}
};

/**
 * @brief Lexical analyzer that splits a raw math expression into Tokens.
 */
class Tokenizer {
public:
    std::vector<Token> tokenize(const std::string& expr) const;
};

std::string tokenTypeToString(TokenType type);

#endif
