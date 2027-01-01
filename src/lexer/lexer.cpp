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
// checking the current char or digit 
char Lexer::peek() {
    if (isAtEnd()) {
        return '\0';
    }

    return source[current];
}
// checking the next char or digit
char Lexer::peekNext() {
    if (current + 1 >= source.length()) {
        return '\0';
    }

    return source[current + 1];
}
// matching the expected and current values
bool Lexer::match(char expected) {
    if (isAtEnd()) {
        return false;
    }

    if (source[current] != expected) {
        return false;
    }

    current++;
    return true;
}
// to identify the variable identifier by lexer
bool Lexer::isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool Lexer::isAlpha(char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           c == '_';
}

bool Lexer::isAlphaNumeric(char c) {
    return isAlpha(c) || isDigit(c);
}

//to recognize both integers and decimel numbers
void Lexer::scanNumber() {

    while (isDigit(peek())) {
        advance();
    }

    if (peek() == '.' && isDigit(peekNext())) {

        advance();

        while (isDigit(peek())) {
            advance();
        }
    }

    addToken(TokenType::NUMBER);
}
//scanning strings and identifying them 
void Lexer::scanString() {

    while (peek() != '"' && !isAtEnd()) {

        if (peek() == '\n') {
            line++;
        }

        advance();
    }

    if (isAtEnd()) {
        cerr << "Unterminated string at line "<< line << endl;
        return;
    }

    advance();

    addToken(TokenType::STRING);
}

//checking identifiers identifying keywords from identifier
void Lexer::scanIdentifier() {

    while (isAlphaNumeric(peek())) {
        advance();
    }

    string text = source.substr(start, current - start);

    static const unordered_map<string, TokenType> keywords = {
        {"let", TokenType::LET},
        {"if", TokenType::IF},
        {"else", TokenType::ELSE},
        {"while", TokenType::WHILE},
        {"print", TokenType::PRINT},
        {"true", TokenType::TRUE},
        {"false", TokenType::FALSE},
        {"null", TokenType::NULL_TOKEN}
    };

    auto it = keywords.find(text);

    if (it != keywords.end()) {
        addToken(it->second);
    }
    else {
        addToken(TokenType::IDENTIFIER);
    }
}

// identifying tokens according to token names
void Lexer::scanToken() {

    char c = advance();

    switch (c) {

        case '(':
            addToken(TokenType::LEFT_PAREN);
            break;

        case ')':
            addToken(TokenType::RIGHT_PAREN);
            break;

        case '{':
            addToken(TokenType::LEFT_BRACE);
            break;

        case '}':
            addToken(TokenType::RIGHT_BRACE);
            break;

        case ',':
            addToken(TokenType::COMMA);
            break;

        case '.':
            addToken(TokenType::DOT);
            break;

        case '-':
            addToken(TokenType::MINUS);
            break;

        case '+':
            addToken(TokenType::PLUS);
            break;

        case ';':
            addToken(TokenType::SEMICOLON);
            break;

        case '*':
            addToken(TokenType::STAR);
            break;

        case '!':
            addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
            break;

        case '=':
            addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
            break;

        case '<':
            addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
            break;

        case '>':
            addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
            break;

        case '/':
            if (match('/')) {
                while (peek() != '\n' && !isAtEnd()) {
                    advance();
                }
            }
            else {
                addToken(TokenType::SLASH);
            }
            break;

        case ' ':
        case '\r':
        case '\t':
            break;

        case '\n':
            line++;
            break;

        case '"':
            scanString();
            break;

        case '&':
         if (match('&')) 
          {
           addToken(TokenType::AND);
           }
         else 
          {
            throw runtime_error("Expected '&' after '&'");
           }
          break;

        case '|':
           if (match('|')) 
           {
             addToken(TokenType::OR);
            }
            else 
            {
              throw runtime_error("Expected '|' after '|'");
            }
        break;

        default:

            if (isDigit(c)) {
                scanNumber();
            }
            else if (isAlpha(c)) {
                scanIdentifier();
            }
            else {
                std::cerr << "Unexpected character '"<< c << "' at line "<< line << std::endl;
            }

            break;
    }
}
// calling scanToken function many times from scanTokens
vector<Token> Lexer::scanTokens() {

    while (!isAtEnd()) {

        start = current;

        scanToken();
    }

    tokens.push_back(
        Token(TokenType::END_OF_FILE, "", line)
    );

    return tokens;
}

