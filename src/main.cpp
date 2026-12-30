

#include <bits/stdc++.h>
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "interpreter/interpreter.h"

using namespace std;

int main()
{
    string source = R"(
        let age = 20;
        print(age + 5);
        print(age * 2);
    )";

    try {
        Lexer lexer(source);
        vector<Token> tokens = lexer.scanTokens();

        Parser parser(tokens);
        vector<unique_ptr<Stmt>> statements = parser.parse();

        Interpreter interpreter;
        interpreter.interpret(statements);
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
