//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_SIZE 100
#define MAX_NUM_TOKENS 50

typedef enum {
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_LITERAL,
    TOKEN_TYPE_INVALID
} TokenType;

typedef struct {
    char token[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

void printToken(const Token *token) {
    const char *typeName;
    switch (token->type) {
        case TOKEN_TYPE_KEYWORD: typeName = "Keyword"; break;
        case TOKEN_TYPE_IDENTIFIER: typeName = "Identifier"; break;
        case TOKEN_TYPE_OPERATOR: typeName = "Operator"; break;
        case TOKEN_TYPE_LITERAL: typeName = "Literal"; break;
        default: typeName = "Invalid"; break;
    }
    printf("Token: %s, Type: %s\n", token->token, typeName);
}

int isKeyword(const char *word) {
    const char *keywords[] = {
        "for", "while", "if", "else", "return", "int", "float", "double", "char",
        "void", "break", "continue", "switch", "case", "default", "struct", "typedef", 
        "include", NULL
    };
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '=' || c == '<' || c == '>';
}

TokenType identifyToken(const char *token) {
    if (isKeyword(token)) {
        return TOKEN_TYPE_KEYWORD;
    } else if (isdigit(token[0])) {
        return TOKEN_TYPE_LITERAL;
    } else if (isalpha(token[0]) || token[0] == '_') {
        return TOKEN_TYPE_IDENTIFIER;
    } else if (isOperator(token[0]) && token[1] == '\0') {
        return TOKEN_TYPE_OPERATOR;
    }
    return TOKEN_TYPE_INVALID;
}

void tokenizeInput(const char *input, Token tokens[], int *tokenCount) {
    char *inputCopy = strdup(input);
    char *token = strtok(inputCopy, " ");
    while (token != NULL) {
        Token newToken;
        strncpy(newToken.token, token, MAX_TOKEN_SIZE);
        newToken.token[MAX_TOKEN_SIZE - 1] = '\0'; // Null-terminate
        newToken.type = identifyToken(newToken.token);
        tokens[(*tokenCount)++] = newToken;
        token = strtok(NULL, " ");
    }
    free(inputCopy);
}

int main() {
    char input[256];
    Token tokens[MAX_NUM_TOKENS];
    int tokenCount = 0;

    printf("Enter a simple expression (e.g., 'for i = 0; i < 10; i++'): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove the newline character

    tokenizeInput(input, tokens, &tokenCount);

    printf("\nParsed Tokens:\n");
    for (int i = 0; i < tokenCount; i++) {
        printToken(&tokens[i]);
    }

    return 0;
}