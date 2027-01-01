#ifndef LETZC_TOKEN_H
#define LETZC_TOKEN_H
using namespace std;

enum class TokenType {
    // Single-character tokens
    LEFT_PAREN,
    RIGHT_PAREN,
    LEFT_BRACE,
    RIGHT_BRACE,
    COMMA,
    DOT,
    MINUS,
    PLUS,
    SEMICOLON,
    SLASH,
    STAR,

    // One or two character tokens
    BANG,
    BANG_EQUAL,
    EQUAL,
    EQUAL_EQUAL,
    GREATER,
    GREATER_EQUAL,
    LESS,
    LESS_EQUAL,
    AND,
    OR,

    // Literals
    IDENTIFIER,
    STRING,
    NUMBER,

    // Keywords
    LET,
    IF,
    ELSE,
    WHILE,
    PRINT,
    TRUE,
    FALSE,
    NULL_TOKEN,

    // End of input
    END_OF_FILE
};

#include <string>
using namespace std;

string tokenTypeToString(TokenType type);

class Token {
public:
    TokenType type;
    string lexeme;
    int line;

    Token(TokenType type, string lexeme, int line);
};

#endif