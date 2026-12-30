
#ifndef LETZC_INTERPRETER_H
#define LETZC_INTERPRETER_H

#include "environment.h"
#include "../parser/ast.h"
#include <vector>
#include <memory>
using namespace std;

class Interpreter {
private:
    Environment environment;

    Value evaluate(const Expr& expr);
    void execute(const Stmt& stmt);

    bool isTruthy(const Value& value);
    string stringify(const Value& value);

public:
    void interpret(const vector<unique_ptr<Stmt>>& statements);
};

#endif
