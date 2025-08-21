//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define MAX_TOKENS 100

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SEMICOLON,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LENGTH];
} Token;

void tokenize(const char *input, Token *tokens, int *tokenCount) {
    const char *ptr = input;
    *tokenCount = 0;

    while (*ptr) {
        // Skip whitespace
        while (isspace(*ptr)) ptr++;

        if (isalpha(*ptr)) { // Identifier
            char *start = (char *) ptr;
            while (isalnum(*ptr) || *ptr == '_') ptr++;
            int length = ptr - start;
            strncpy(tokens[*tokenCount].value, start, length);
            tokens[*tokenCount].value[length] = '\0';
            tokens[*tokenCount].type = TOKEN_IDENTIFIER;
            (*tokenCount)++;
        } else if (isdigit(*ptr)) { // Number
            char *start = (char *) ptr;
            while (isdigit(*ptr)) ptr++;
            int length = ptr - start;
            strncpy(tokens[*tokenCount].value, start, length);
            tokens[*tokenCount].value[length] = '\0';
            tokens[*tokenCount].type = TOKEN_NUMBER;
            (*tokenCount)++;
        } else if (strchr("+-*/", *ptr)) { // Operator
            tokens[*tokenCount].value[0] = *ptr;
            tokens[*tokenCount].value[1] = '\0';
            tokens[*tokenCount].type = TOKEN_OPERATOR;
            ptr++;
            (*tokenCount)++;
        } else if (*ptr == ';') { // Semicolon
            tokens[*tokenCount].value[0] = *ptr;
            tokens[*tokenCount].value[1] = '\0';
            tokens[*tokenCount].type = TOKEN_SEMICOLON;
            ptr++;
            (*tokenCount)++;
        } else { // Unknown token
            tokens[*tokenCount].value[0] = *ptr;
            tokens[*tokenCount].value[1] = '\0';
            tokens[*tokenCount].type = TOKEN_UNKNOWN;
            ptr++;
            (*tokenCount)++;
        }
    }
}

void printTokens(const Token *tokens, int tokenCount) {
    for (int i = 0; i < tokenCount; i++) {
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER:
                printf("Identifier: %s\n", tokens[i].value);
                break;
            case TOKEN_NUMBER:
                printf("Number: %s\n", tokens[i].value);
                break;
            case TOKEN_OPERATOR:
                printf("Operator: %s\n", tokens[i].value);
                break;
            case TOKEN_SEMICOLON:
                printf("Semicolon: %s\n", tokens[i].value);
                break;
            case TOKEN_UNKNOWN:
                printf("Unknown: %s\n", tokens[i].value);
                break;
        }
    }
}

int main() {
    char input[MAX_LENGTH];
    Token tokens[MAX_TOKENS];
    int tokenCount;

    printf("Enter a simple C-like statement (e.g., x = 10 + 2;): ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove newline character

    tokenize(input, tokens, &tokenCount);
    printTokens(tokens, tokenCount);

    return 0;
}