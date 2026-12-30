
#include "environment.h"
#include <stdexcept>

using namespace std;

// Store a new variable
void Environment::define(const string& name, Value value) {
    values[name] = value;
}

// Retrieve a variable's value
Value Environment::get(const Token& name) {
    if (values.find(name.lexeme) == values.end()) {
        throw runtime_error(
            "Undefined variable '" + name.lexeme + "' at line " + to_string(name.line)
        );
    }

    return values[name.lexeme];
}

// Update an existing variable
void Environment::assign(const Token& name, Value value) {
    if (values.find(name.lexeme) == values.end()) {
        throw runtime_error(
            "Cannot assign to undefined variable '" +name.lexeme + "' at line " + to_string(name.line)
        );
    }

    values[name.lexeme] = value;
}
