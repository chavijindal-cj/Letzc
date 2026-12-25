#include "lexer.h"
using namespace std;

Lexer::Lexer(string source) {
    this->source = source;
}

bool Lexer::isAtEnd() {
    return current >= source.length();
}

char Lexer::advance() {
    return source[current++];
}

void Lexer::addToken(TokenType type) {
    string text = source.substr(start, current - start);
    tokens.push_back(Token(type, text, line));
}

void Lexer::testBasicOperations() {
    start = current;

    while (!isAtEnd()) {
        char ch=advance();
        cout << ch << endl;
    }
}