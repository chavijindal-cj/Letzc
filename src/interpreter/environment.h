
#ifndef LETZC_ENVIRONMENT_H
#define LETZC_ENVIRONMENT_H

#include <unordered_map>
#include <string>
#include "value.h"
#include "../lexer/token.h"
using namespace std;

class Environment {
private:
    unordered_map<string, Value> values;

public:
    void define(const string& name, Value value);

    Value get(const Token& name);

    void assign(const Token& name, Value value);
};

#endif
