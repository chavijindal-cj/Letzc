/*#include <iostream>
using namespace std;

int main() {
    cout << "Welcome to Letzc!" << endl;
    cout << "Your programming language journey begins here." << endl;

    return 0;
}
#include <iostream>
#include "lexer/token.h"

using namespace std;

int main() {

    Token myToken(TokenType::NUMBER, "25", 1);

    cout << "Token Lexeme: " << myToken.lexeme << endl;
    cout << "Token Line: " << myToken.line << endl;

    return 0;
}
#include <iostream>
#include "lexer/lexer.h"

int main() {
    Lexer lexer("let age");

    lexer.testBasicOperations();

    return 0;
}
#include <iostream>
#include "lexer/lexer.h"

using namespace std;

int main() {

    string source = R"(
        let age = 20;
        print(age + 5);
    )";

    Lexer lexer(source);

    vector<Token> tokens = lexer.scanTokens();

    for (const Token& token : tokens) {

        cout << "Lexeme: " << token.lexeme
             << " | Line: " << token.line << endl;
    }

    return 0;
}*/
#include <bits/stdc++.h>
#include "lexer/lexer.h"
using namespace std;

int main()
{
    string source = R"(
        let age = 20;
        print(age + 5);
    )";

    Lexer lexer(source);

    vector<Token> tokens = lexer.scanTokens();
   
    cout << left << setw(20) << "TOKEN TYPE"<< setw(15) << "LEXEME"<< "LINE" << endl;

          cout << "------------------------------------------------" << endl;

    for (const Token& token : tokens)
    {
        cout << left << setw(20) << tokenTypeToString(token.type) << setw(15) << token.lexeme<< token.line << endl;
    }
     return 0;
}