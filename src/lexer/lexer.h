#ifndef LETZC_LEXER_H
#define LETZC_LEXER_H

#include <bits/stdc++.h>
#include "token.h"
using namespace std;

class Lexer {
private:
    string source;

    vector<Token> tokens;

    int start = 0;
    int current = 0;
    int line = 1;

 bool isAtEnd();
 char advance();
 void addToken(TokenType type);

 char peek();
 char peekNext();
 bool match(char expected);
 
 void scanToken();
 void scanString();
 void scanNumber();
 void scanIdentifier();

 bool isDigit(char c);
 bool isAlpha(char c);
 bool isAlphaNumeric(char c);

public:
    Lexer(string source);

    vector<Token> scanTokens();
};

#endif