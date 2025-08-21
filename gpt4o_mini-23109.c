//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 100
#define TOKEN_LIST_SIZE 100

typedef enum {
    TOKEN_VARIABLE,
    TOKEN_OPERATOR,
    TOKEN_NUMBER,
    TOKEN_FUNCTION,
    TOKEN_OPEN_PAREN,
    TOKEN_CLOSE_PAREN,
    TOKEN_SEMICOLON,
    TOKEN_INVALID,
    TOKEN_END
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

Token tokenList[TOKEN_LIST_SIZE];
int tokenCount = 0;

void addToken(const char *value, TokenType type) {
    if (tokenCount < TOKEN_LIST_SIZE) {
        strncpy(tokenList[tokenCount].value, value, MAX_TOKEN_LENGTH);
        tokenList[tokenCount].type = type;
        tokenCount++;
    }
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int isDigit(char c) {
    return c >= '0' && c <= '9';
}

int isAlpha(char c) {
    return isalpha(c) || c == '_';
}

void tokenize(const char *input) {
    char currentToken[MAX_TOKEN_LENGTH];
    int position = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (isspace(input[i])) {
            continue;
        }

        if (isAlpha(input[i])) {
            position = 0;
            while (isAlpha(input[i]) || isdigit(input[i])) {
                currentToken[position++] = input[i++];
            }
            currentToken[position] = '\0';
            i--; // Step back for the outer loop
            addToken(currentToken, TOKEN_VARIABLE);
        } else if (isDigit(input[i])) {
            position = 0;
            while (isDigit(input[i])) {
                currentToken[position++] = input[i++];
            }
            currentToken[position] = '\0';
            i--; // Step back for the outer loop
            addToken(currentToken, TOKEN_NUMBER);
        } else if (isOperator(input[i])) {
            currentToken[0] = input[i];
            currentToken[1] = '\0';
            addToken(currentToken, TOKEN_OPERATOR);
        } else if (input[i] == '(') {
            currentToken[0] = input[i];
            currentToken[1] = '\0';
            addToken(currentToken, TOKEN_OPEN_PAREN);
        } else if (input[i] == ')') {
            currentToken[0] = input[i];
            currentToken[1] = '\0';
            addToken(currentToken, TOKEN_CLOSE_PAREN);
        } else if (input[i] == ';') {
            currentToken[0] = input[i];
            currentToken[1] = '\0';
            addToken(currentToken, TOKEN_SEMICOLON);
        } else {
            currentToken[0] = input[i];
            currentToken[1] = '\0';
            addToken(currentToken, TOKEN_INVALID);
        }
    }
    addToken("", TOKEN_END); // End token
}

void parseTokens() {
    for (int i = 0; i < tokenCount; i++) {
        switch (tokenList[i].type) {
            case TOKEN_VARIABLE:
                printf("Found variable: %s\n", tokenList[i].value);
                break;
            case TOKEN_NUMBER:
                printf("Found number: %s\n", tokenList[i].value);
                break;
            case TOKEN_OPERATOR:
                printf("Found operator: %s\n", tokenList[i].value);
                break;
            case TOKEN_OPEN_PAREN:
                printf("Found opening parenthesis: %s\n", tokenList[i].value);
                break;
            case TOKEN_CLOSE_PAREN:
                printf("Found closing parenthesis: %s\n", tokenList[i].value);
                break;
            case TOKEN_SEMICOLON:
                printf("Found semicolon: %s\n", tokenList[i].value);
                break;
            case TOKEN_INVALID:
                printf("Invalid token encountered: %s\n", tokenList[i].value);
                break;
            case TOKEN_END:
                printf("End of token stream.\n");
                break;
            default:
                break;
        }
    }
}

int main() {
    const char *sourceCode = "int myFunction(int a, int b); a + b;";

    printf("Tokenizing input: %s\n", sourceCode);
    tokenize(sourceCode);
    parseTokens();

    return 0;
}