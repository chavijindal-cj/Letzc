
#include "ast_printer.h"
#include <bits/stdc++.h>
using namespace std;

string ASTPrinter::print(const Expr& expr) {
    return printExpr(expr);
}

string ASTPrinter::printExpr(const Expr& expr) {

    if (auto variable = dynamic_cast<const VariableExpr*>(&expr)) {
    return variable->name.lexeme;
    }
    // Literal expression
    if (const auto* literal = dynamic_cast<const LiteralExpr*>(&expr)) {
        return literal->value.lexeme;
    }

    // Binary expression
    if (const auto* binary = dynamic_cast<const BinaryExpr*>(&expr)) {
        return "(" +
            binary->op.lexeme + " " +
            printExpr(*binary->left) + " " +
            printExpr(*binary->right) + ")";
    }

    // Unary expression
    if (const auto* unary = dynamic_cast<const UnaryExpr*>(&expr)) {
        return "(" +
            unary->op.lexeme + " " +
            printExpr(*unary->right) + ")";
    }

    // Grouping expression
    if (const auto* grouping = dynamic_cast<const GroupingExpr*>(&expr)) {
        return "(group " +
            printExpr(*grouping->expression) + ")";
    }

    throw runtime_error("Unknown expression type");
}
