

#include <bits/stdc++.h>
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "interpreter/interpreter.h"

using namespace std;

int main()
{
    /*string source = R"(
    let age = 20;
    age = 25;
    print(age);
    age = age + 5;
    print(age);
    )";*/
    string source= R"(let age = 20;
     marks = 90;)";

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
