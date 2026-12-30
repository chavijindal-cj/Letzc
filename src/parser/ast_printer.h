
#ifndef LETZC_AST_PRINTER_H
#define LETZC_AST_PRINTER_H

#include <bits/stdc++.h>
#include "ast.h"
using namespace std;

class ASTPrinter {
public:
    string print(const Expr& expr);

private:
    string printExpr(const Expr& expr);
};

#endif
