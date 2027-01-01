#include<bits/stdc++.h>
#include "interpreter.h"
using namespace std;

// Converting a Value into printable text
string Interpreter::stringify(const Value& value) {

    if (holds_alternative<double>(value)) {
    ostringstream out;
    out << setprecision(15) << get<double>(value);
    return out.str();
}

    if (holds_alternative<string>(value)) {
        return get<string>(value);
    }

    if (holds_alternative<bool>(value)) {
        return get<bool>(value) ? "true" : "false";
    }

    return "null";
}


// Check whether a value is truthy
bool Interpreter::isTruthy(const Value& value) {

    if (holds_alternative<nullptr_t>(value)) {
        return false;
    }

    if (holds_alternative<bool>(value)) {
        return get<bool>(value);
    }

    return true;
}


// Evaluate expressions
Value Interpreter::evaluate(const Expr& expr) {

    // Literal expression
    if (const auto* literal = dynamic_cast<const LiteralExpr*>(&expr)) {

        Token token = literal->value;

        if (token.type == TokenType::NUMBER) {
            return stod(token.lexeme);
        }

        if (token.type == TokenType::STRING) {
            return token.lexeme.substr(1, token.lexeme.length() - 2);
        }

        if (token.type == TokenType::TRUE) {
            return true;
        }

        if (token.type == TokenType::FALSE) {
            return false;
        }

        if (token.type == TokenType::NULL_TOKEN) {
            return nullptr;
        }
    }

    // Variable expression
    if (const auto* variable = dynamic_cast<const VariableExpr*>(&expr)) {
        return environment.get(variable->name);
    }

    // Assignment expression
 if (const auto* assignment = dynamic_cast<const AssignExpr*>(&expr)) {

    Value value = evaluate(*assignment->value);

    environment.assign(assignment->name, value);

    return value;
}

    // Grouping expression
    if (const auto* grouping = dynamic_cast<const GroupingExpr*>(&expr)) {
        return evaluate(*grouping->expression);
    }

    // Unary expression
    if (const auto* unary = dynamic_cast<const UnaryExpr*>(&expr)) {

        Value right = evaluate(*unary->right);

        if (unary->op.type == TokenType::MINUS) {

            if (!holds_alternative<double>(right)) {
                throw runtime_error("Operand must be a number.");
            }

            return -get<double>(right);
        }

        if (unary->op.type == TokenType::BANG) {
            return !isTruthy(right);
        }
    }

    // Binary expression
    if (const auto* binary = dynamic_cast<const BinaryExpr*>(&expr)) {

       Value left = evaluate(*binary->left);

       // Handle logical operators first
       if (binary->op.type == TokenType::AND ||binary->op.type == TokenType::OR)
       {
          if (!holds_alternative<bool>(left))
          throw runtime_error("Logical operands must be booleans.");

          bool leftBool = get<bool>(left);

          // Short-circuit evaluation
          if (binary->op.type == TokenType::AND && !leftBool)
          return false;

          if (binary->op.type == TokenType::OR && leftBool)
          return true;

          Value right = evaluate(*binary->right);

          if (!holds_alternative<bool>(right))
            throw runtime_error("Logical operands must be booleans.");

          bool rightBool = get<bool>(right);

          if (binary->op.type == TokenType::AND)
           return leftBool && rightBool;

         return leftBool || rightBool;
        }
        Value right = evaluate(*binary->right);

        // Addition numbers or strings
        if (binary->op.type == TokenType::PLUS) {

           if (holds_alternative<double>(left) &&holds_alternative<double>(right)) 
           {
               return get<double>(left) + get<double>(right);
            }

           if (holds_alternative<string>(left) && holds_alternative<string>(right)) 
           {
                return get<string>(left) + get<string>(right);
            }
            throw runtime_error( "Operands of '+' must both be numbers or both be strings." );
        }

        if (binary->op.type == TokenType::MINUS ||
            binary->op.type == TokenType::STAR ||
            binary->op.type == TokenType::SLASH) {

            if (!holds_alternative<double>(left) ||!holds_alternative<double>(right)) 
            {
                throw runtime_error("Operands must be numbers.");
            }

            double a = get<double>(left);
            double b = get<double>(right);

            switch (binary->op.type) {

                //case TokenType::PLUS:
                  //  return a + b;

                case TokenType::MINUS:
                    return a - b;

                case TokenType::STAR:
                    return a * b;

                case TokenType::SLASH:
                    if (b == 0) {
                        throw runtime_error("Division by zero.");
                    }
                    return a / b;

                default:
                    break;
            }
        }

      if (binary->op.type == TokenType::GREATER || binary->op.type == TokenType::GREATER_EQUAL ||binary->op.type == TokenType::LESS ||binary->op.type == TokenType::LESS_EQUAL)
      {
        if (!holds_alternative<double>(left) || !holds_alternative<double>(right))
         {
          throw runtime_error("Comparison operands must be numbers.");
          }
      }
        if (binary->op.type == TokenType::GREATER)
            return get<double>(left) > get<double>(right);

        if (binary->op.type == TokenType::GREATER_EQUAL)
            return get<double>(left) >= get<double>(right);

        if (binary->op.type == TokenType::LESS)
            return get<double>(left) < get<double>(right);

        if (binary->op.type == TokenType::LESS_EQUAL)
            return get<double>(left) <= get<double>(right);

        if (binary->op.type == TokenType::EQUAL_EQUAL)
            return left == right;

        if (binary->op.type == TokenType::BANG_EQUAL)
            return left != right;
    }

    throw runtime_error("Unknown expression type.");
}


// Execute statements
void Interpreter::execute(const Stmt& stmt) {

    // Print statement
    if (const auto* printStmt = dynamic_cast<const PrintStmt*>(&stmt)) {

        Value value = evaluate(*printStmt->expression);

        cout << stringify(value) << endl;
        return;
    }

    // Variable declaration
    if (const auto* varStmt = dynamic_cast<const VarStmt*>(&stmt)) {

        Value value = evaluate(*varStmt->initializer);

        environment.define(varStmt->name.lexeme, value);
        return;
    }

    // Expression statement
    if (const auto* expressionStmt =
        dynamic_cast<const ExpressionStmt*>(&stmt)) {

        evaluate(*expressionStmt->expression);
        return;
    }

    if (auto ifStmt = dynamic_cast<const IfStmt*>(&stmt))
    {
       Value condition = evaluate(*ifStmt->condition);
       if (isTruthy(condition))
        execute(*ifStmt->thenBranch);
       else if (ifStmt->elseBranch != nullptr)
        execute(*ifStmt->elseBranch);
     return;
    }

    if (auto blockStmt = dynamic_cast<const BlockStmt*>(&stmt))
    {
      for (const auto& statement : blockStmt->statements)
        execute(*statement);
     return;
    }
     throw runtime_error("Unknown statement type.");
}


// Execute the complete program
void Interpreter::interpret(
    const vector<unique_ptr<Stmt>>& statements) {

    try {
        for (const auto& statement : statements) {
            execute(*statement);
        }
    }
    catch (const exception& e) {
        cerr << "Runtime Error: " << e.what() << endl;
    }
}
