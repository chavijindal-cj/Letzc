
#ifndef LETZC_PARSER_H
#define LETZC_PARSER_H

#include <bits/stdc++.h>
#include "../lexer/token.h"
#include "ast.h"
using namespace std;

class Parser {
private:
    vector<Token> tokens;
    int current = 0;

    // Helper functions
    bool isAtEnd();
    Token peek();
    Token previous();
    bool check(TokenType type);
    Token advance();
    bool match(std::initializer_list<TokenType> types);
    Token consume(TokenType type, const std::string& message);

    // Expression parsing functions
    unique_ptr<Expr> logicalOr();
    unique_ptr<Expr> logicalAnd();
    unique_ptr<Expr> expression();
    unique_ptr<Expr> assignment();
    unique_ptr<Expr> equality();
    unique_ptr<Expr> comparison();
    unique_ptr<Expr> term();
    unique_ptr<Expr> factor();
    unique_ptr<Expr> unary();
    unique_ptr<Expr> primary();
    
    // Statement parsing
    unique_ptr<Stmt> statement();
    unique_ptr<Stmt> printStatement();
    unique_ptr<Stmt> expressionStatement();
    unique_ptr<Stmt> ifStatement();
    unique_ptr<Stmt> blockStatement();

    // Variable declaration parsing
    unique_ptr<Stmt> declaration();
    unique_ptr<Stmt> varDeclaration();

public:
    explicit Parser(vector<Token> tokens);

    vector<unique_ptr<Stmt>> parse();
};

#endif
