//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_OPEN_PAREN,
    TOKEN_CLOSE_PAREN,
    TOKEN_SEMICOLON,
    TOKEN_UNKNOWN,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LENGTH];
} Token;

char *source;
size_t position;

void initializeLexer(char *src) {
    source = src;
    position = 0;
}

char currentChar() {
    return source[position];
}

void advance() {
    position++;
}

Token nextToken() {
    while (isspace(currentChar())) {
        advance();
    }

    if (currentChar() == '\0') {
        Token endToken = {TOKEN_END, ""};
        return endToken;
    }

    Token token;

    if (isalpha(currentChar())) {
        size_t len = 0;
        while (isalnum(currentChar()) || currentChar() == '_') {
            if (len < MAX_LENGTH - 1) {
                token.value[len++] = currentChar();
            }
            advance();
        }
        token.value[len] = '\0';
        token.type = TOKEN_IDENTIFIER;

    } else if (isdigit(currentChar())) {
        size_t len = 0;
        while (isdigit(currentChar())) {
            if (len < MAX_LENGTH - 1) {
                token.value[len++] = currentChar();
            }
            advance();
        }
        token.value[len] = '\0';
        token.type = TOKEN_NUMBER;

    } else if (currentChar() == '+') {
        token.type = TOKEN_OPERATOR;
        strcpy(token.value, "+");
        advance();

    } else if (currentChar() == '-') {
        token.type = TOKEN_OPERATOR;
        strcpy(token.value, "-");
        advance();
        
    } else if (currentChar() == '*') {
        token.type = TOKEN_OPERATOR;
        strcpy(token.value, "*");
        advance();

    } else if (currentChar() == '/') {
        token.type = TOKEN_OPERATOR;
        strcpy(token.value, "/");
        advance();

    } else if (currentChar() == '(') {
        token.type = TOKEN_OPEN_PAREN;
        strcpy(token.value, "(");
        advance();

    } else if (currentChar() == ')') {
        token.type = TOKEN_CLOSE_PAREN;
        strcpy(token.value, ")");
        advance();

    } else if (currentChar() == ';') {
        token.type = TOKEN_SEMICOLON;
        strcpy(token.value, ";");
        advance();

    } else {
        token.type = TOKEN_UNKNOWN;
        token.value[0] = currentChar();
        token.value[1] = '\0';
        advance();
    }
    
    return token;
}

void parse(char *input) {
    initializeLexer(input);
    
    Token token = nextToken();
    
    while (token.type != TOKEN_END) {
        switch (token.type) {
            case TOKEN_IDENTIFIER:
                printf("Identifier: %s\n", token.value);
                break;
            case TOKEN_NUMBER:
                printf("Number: %s\n", token.value);
                break;
            case TOKEN_OPERATOR:
                printf("Operator: %s\n", token.value);
                break;
            case TOKEN_OPEN_PAREN:
                printf("Open Parenthesis: %s\n", token.value);
                break;
            case TOKEN_CLOSE_PAREN:
                printf("Close Parenthesis: %s\n", token.value);
                break;
            case TOKEN_SEMICOLON:
                printf("Semicolon: %s\n", token.value);
                break;
            case TOKEN_UNKNOWN:
                printf("Unknown Token: %s\n", token.value);
                break;
            default:
                break;
        }
        
        token = nextToken();
    }
}

int main() {
    char input[MAX_LENGTH] = "int main() { int x = 10 + 20; return x; }";

    printf("Parsing input: %s\n", input);
    parse(input);
    
    return 0;
}