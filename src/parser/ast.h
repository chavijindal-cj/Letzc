
#ifndef LETZC_AST_H
#define LETZC_AST_H

#include <bits/stdc++.h>
#include "../lexer/token.h"
using namespace std;

// Base class for all expression nodes
class Expr {
public:
    virtual ~Expr() = default;
};

// Base class for all statements
class Stmt {
public:
    virtual ~Stmt() = default;
};

// Represents numbers, strings, booleans and null
class LiteralExpr : public Expr {
public:
    Token value;

    explicit LiteralExpr(Token value): value(move(value)) {}
};
// to recognize variables
class VariableExpr : public Expr {
public:
    Token name;

    explicit VariableExpr(Token name)
        : name(std::move(name)) {}
};

// to assign and change the assigned values

class AssignExpr : public Expr {
public:
    Token name;
    unique_ptr<Expr> value;

    AssignExpr(Token name, unique_ptr<Expr> value): name(move(name)),value(move(value)) {}
};

// Represents expressions inside parentheses
class GroupingExpr : public Expr {
public:
    unique_ptr<Expr> expression;

    explicit GroupingExpr(unique_ptr<Expr> expression) : expression(move(expression)) {}
};

// Represents unary operations: -5, !true
class UnaryExpr : public Expr {
public:
    Token op;
    unique_ptr<Expr> right;
    UnaryExpr(Token op, unique_ptr<Expr> right): op(move(op)), right(move(right)) {}
};

// Represents binary operations: 2 + 3, 4 * 5
class BinaryExpr : public Expr {
public:
    unique_ptr<Expr> left;
    Token op;
    unique_ptr<Expr> right;

    BinaryExpr(unique_ptr<Expr> left, Token op, unique_ptr<Expr> right): left(move(left)),op(move(op)),right(move(right)) {}
};


// Represents print statements: print(10);
class PrintStmt : public Stmt {
public:
    unique_ptr<Expr> expression;

    explicit PrintStmt(std::unique_ptr<Expr> expression): expression(std::move(expression)) {}
};

// Represents expression statements: 10 + 20;
class ExpressionStmt : public Stmt {
public:
    unique_ptr<Expr> expression;

    explicit ExpressionStmt(unique_ptr<Expr> expression) : expression(std::move(expression)) {}
};

// Represents variable declarations
class VarStmt : public Stmt {
public:
    Token name;
    unique_ptr<Expr> initializer;

    VarStmt(Token name, unique_ptr<Expr> initializer): name(move(name)),initializer(move(initializer)) 
    {}
};

#endif
