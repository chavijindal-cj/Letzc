#include "parser.h"
#include <bits/stdc++.h>
using namespace std;

Parser::Parser(vector<Token> tokens): tokens(move(tokens)) {}

// Checks whether all tokens have been consumed
bool Parser::isAtEnd() {
    return peek().type == TokenType::END_OF_FILE;
}

// Returns the current token without consuming it
Token Parser::peek() {
    return tokens[current];
}

// Returns the previously consumed token
Token Parser::previous() {
    return tokens[current - 1];
}

// Checks the type of the current token
bool Parser::check(TokenType type) {
    if (isAtEnd()) {
        return type == TokenType::END_OF_FILE;
    }

    return peek().type == type;
}

// Consumes the current token
Token Parser::advance() {
    if (!isAtEnd()) {
        current++;
    }

    return previous();
}

// Checks multiple possible token types
bool Parser::match(initializer_list<TokenType> types) {
    for (TokenType type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }

    return false;
}

// Requires a particular token
Token Parser::consume(TokenType type, const string& message) {
    if (check(type)) {
        return advance();
    }

    throw runtime_error(
        message + " at line " + to_string(peek().line)
    );
}

// Entry point for expression parsing
vector<unique_ptr<Stmt>> Parser::parse() {
    vector<unique_ptr<Stmt>> statements;

    while (!isAtEnd()) {
        statements.push_back(declaration());
    }

    return statements;
}

unique_ptr<Expr> Parser::expression() {
    return assignment();
}

// it resolves issue of assignment 
unique_ptr<Expr> Parser::assignment() {

    auto expr = logicalOr();

    if (match({TokenType::EQUAL})) {

        Token equals = previous();

        auto value = assignment();

        if (auto variable = dynamic_cast<VariableExpr*>(expr.get())) {

            Token name = variable->name;

            return make_unique<AssignExpr>(
                name,
                move(value)
            );
        }

        throw runtime_error(
            "Invalid assignment target at line " +
            to_string(equals.line)
        );
    }

    return expr;
}
// Equality: == and !=
unique_ptr<Expr> Parser::equality() {
    auto expr = comparison();

    while (match({TokenType::EQUAL_EQUAL, TokenType::BANG_EQUAL})) {
        Token op = previous();
        auto right = comparison();

        expr = make_unique<BinaryExpr>(
            move(expr), op, move(right)
        );
    }

    return expr;
}

// Comparison: >, >=, <, <=
unique_ptr<Expr> Parser::comparison() {
    auto expr = term();

    while (match({
        TokenType::GREATER,
        TokenType::GREATER_EQUAL,
        TokenType::LESS,
        TokenType::LESS_EQUAL
    })) {
        Token op = previous();
        auto right = term();

        expr = make_unique<BinaryExpr>(
            move(expr), op, move(right)
        );
    }

    return expr;
}

// Addition and subtraction
unique_ptr<Expr> Parser::term() {
    auto expr = factor();

    while (match({TokenType::PLUS, TokenType::MINUS})) {
        Token op = previous();
        auto right = factor();

        expr = make_unique<BinaryExpr>(
            move(expr), op, move(right)
        );
    }

    return expr;
}

// Multiplication and division
unique_ptr<Expr> Parser::factor() {
    auto expr = unary();

    while (match({TokenType::STAR, TokenType::SLASH})) {
        Token op = previous();
        auto right = unary();

        expr = make_unique<BinaryExpr>(
            move(expr), op, move(right)
        );
    }

    return expr;
}

// Unary operations: ! and -
unique_ptr<Expr> Parser::unary() {
    if (match({TokenType::BANG, TokenType::MINUS})) {
        Token op = previous();
        auto right = unary();

        return make_unique<UnaryExpr>(
            op, move(right)
        );
    }

    return primary();
}

// Basic expressions
unique_ptr<Expr> Parser::primary() {

    if (match({
        TokenType::NUMBER,
        TokenType::STRING,
        TokenType::TRUE,
        TokenType::FALSE,
        TokenType::NULL_TOKEN
    })) {
        return make_unique<LiteralExpr>(previous());
    }

    if (match({TokenType::IDENTIFIER})) {
    return make_unique<VariableExpr>(previous());
    }
    
    if (match({TokenType::LEFT_PAREN})) {
        auto expr = expression();

        consume(
            TokenType::RIGHT_PAREN,
            "Expected ')' after expression"
        );

        return make_unique<GroupingExpr>(move(expr));
    }
    

    throw runtime_error(
        "Expected an expression at line " +
        to_string(peek().line)
    );
}
// Parses declarations and statements
unique_ptr<Stmt> Parser::declaration() {
    if (match({TokenType::LET})) {
        return varDeclaration();
    }

    return statement();
}

// Parses a variable declaration
unique_ptr<Stmt> Parser::varDeclaration() {
    Token name = consume(
        TokenType::IDENTIFIER,
        "Expected variable name"
    );

    consume(
        TokenType::EQUAL,
        "Expected '=' after variable name"
    );

    auto initializer = expression();

    consume(
        TokenType::SEMICOLON,
        "Expected ';' after variable declaration"
    );

    return make_unique<VarStmt>(
        name, move(initializer)
    );
}

// Determines which statement to parse
unique_ptr<Stmt> Parser::statement() {
    if (match({TokenType::IF}))
        return ifStatement();
    
    if (match({TokenType::PRINT})) 
        return printStatement();

    if (match({TokenType::LEFT_BRACE}))
        return blockStatement();
        
    return expressionStatement();
}

// Parses print(expression);
unique_ptr<Stmt> Parser::printStatement() {
    consume(
        TokenType::LEFT_PAREN,
        "Expected '(' after print"
    );

    auto value = expression();

    consume(
        TokenType::RIGHT_PAREN,
        "Expected ')' after print expression"
    );

    consume(
        TokenType::SEMICOLON,
        "Expected ';' after print statement"
    );

    return make_unique<PrintStmt>(move(value));
}

// Parses an expression followed by a semicolon
unique_ptr<Stmt> Parser::expressionStatement() {
    auto expr = expression();

    consume(TokenType::SEMICOLON,"Expected ';' after expression");

    return make_unique<ExpressionStmt>(move(expr));
}

// to add the and and or logical operators as work for binary cases 

unique_ptr<Expr> Parser::logicalOr() {

    auto expr = logicalAnd();

    while (match({TokenType::OR})) {

        Token op = previous();
        auto right = logicalAnd();

        expr = make_unique<BinaryExpr>(move(expr),op,move(right));
    }

    return expr;
}


unique_ptr<Expr> Parser::logicalAnd() {

    auto expr = equality();

    while (match({TokenType::AND})) {

        Token op = previous();
        auto right = equality();

        expr = make_unique<BinaryExpr>(move(expr),op,move(right));
    }

    return expr;
}

unique_ptr<Stmt> Parser::ifStatement()
{
    consume(TokenType::LEFT_PAREN, "Expected '(' after 'if'");

    auto condition = expression();

    consume(TokenType::RIGHT_PAREN, "Expected ')' after if condition");

    auto thenBranch = statement();

    unique_ptr<Stmt> elseBranch = nullptr;

    if (match({TokenType::ELSE}))
    {
        elseBranch = statement();
    }

    return make_unique<IfStmt>(move(condition),move(thenBranch),move(elseBranch));
}

unique_ptr<Stmt> Parser::blockStatement()
{
    vector<unique_ptr<Stmt>> statements;

    while (!check(TokenType::RIGHT_BRACE) && !isAtEnd())
    {
        statements.push_back(declaration());
    }

    consume(TokenType::RIGHT_BRACE, "Expected '}' after block");

    return make_unique<BlockStmt>(move(statements));
}
