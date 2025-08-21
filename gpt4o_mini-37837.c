//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256
#define MAX_TOKENS 100

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_UNKNOWN,
    TOKEN_END_OF_FILE
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LEN];
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int tokenCount;
} TokenList;

void tokenize(const char *input, TokenList *tokenList) {
    const char *ptr = input;
    tokenList->tokenCount = 0;

    while (*ptr) {
        // Skip whitespace
        while (*ptr == ' ' || *ptr == '\t' || *ptr == '\n') {
            ptr++;
        }

        if (*ptr == '\0') break;

        Token token;
        if (isalpha(*ptr)) { // Identifier
            int len = 0;
            while (isalnum(*ptr) || *ptr == '_') {
                token.value[len++] = *ptr++;
            }
            token.value[len] = '\0';
            token.type = TOKEN_IDENTIFIER;
        } else if (isdigit(*ptr)) { // Number
            int len = 0;
            while (isdigit(*ptr)) {
                token.value[len++] = *ptr++;
            }
            token.value[len] = '\0';
            token.type = TOKEN_NUMBER;
        } else if (strchr("+-*/=", *ptr)) { // Operators
            token.value[0] = *ptr++;
            token.value[1] = '\0';
            token.type = TOKEN_OPERATOR;
        } else {
            token.value[0] = *ptr++;
            token.value[1] = '\0';
            token.type = TOKEN_UNKNOWN;
        }

        if (tokenList->tokenCount < MAX_TOKENS) {
            tokenList->tokens[tokenList->tokenCount++] = token;
        }
    }

    // Mark end of file
    tokenList->tokens[tokenList->tokenCount].type = TOKEN_END_OF_FILE;
}

void printTokens(const TokenList *tokenList) {
    for (int i = 0; i < tokenList->tokenCount; i++) {
        printf("Token: Type=%d, Value=%s\n", tokenList->tokens[i].type, tokenList->tokens[i].value);
    }
}

void freeTokenList(TokenList *tokenList) {
    // Placeholder for cleanup if necessary
    tokenList->tokenCount = 0;
}

int main(void) {
    char input[MAX_LEN];

    printf("Enter a C syntax line:\n");
    if (fgets(input, MAX_LEN, stdin) != NULL) {
        TokenList tokenList;
        tokenize(input, &tokenList);
        printTokens(&tokenList);
        freeTokenList(&tokenList);
    }

    return 0;
}