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
}*/
#include <iostream>
#include "lexer/lexer.h"

int main() {
    Lexer lexer("let age");

    lexer.testBasicOperations();

    return 0;
}