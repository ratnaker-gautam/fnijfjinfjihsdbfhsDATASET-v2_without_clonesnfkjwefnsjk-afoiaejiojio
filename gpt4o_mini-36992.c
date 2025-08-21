//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_NUM_TOKENS 100

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SEPARATOR,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

Token tokens[MAX_NUM_TOKENS];
int tokenCount = 0;

const char *keywords[] = {
    "int", "float", "double", "char", "if", "else", "while", "for",
    "return", "void", "break", "continue", "switch", "case", "default",
    "struct", "typedef", "enum", "extern", "static", "const", NULL
};

int isKeyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType identifyTokenType(const char *token) {
    if (isKeyword(token)) {
        return TOKEN_KEYWORD;
    }
    if (isdigit(token[0])) {
        return TOKEN_NUMBER;
    }
    if (isalpha(token[0]) || token[0] == '_') {
        return TOKEN_IDENTIFIER;
    }
    if (strchr("+-*/=<>!%;,(){}", token[0]) != NULL) {
        return TOKEN_OPERATOR;
    }
    return TOKEN_UNKNOWN;
}

void addToken(const char *token) {
    if (tokenCount < MAX_NUM_TOKENS) {
        strcpy(tokens[tokenCount].value, token);
        tokens[tokenCount].type = identifyTokenType(token);
        tokenCount++;
    } else {
        printf("Token limit exceeded\n");
    }
}

void tokenize(const char *line) {
    char *token;
    char *lineCopy = strdup(line); // Create a mutable copy of the line
    token = strtok(lineCopy, " \t\n");

    while (token != NULL) {
        addToken(token);
        token = strtok(NULL, " \t\n");
    }
    free(lineCopy);
}

void printTokens() {
    printf("Token Count: %d\n", tokenCount);
    for (int i = 0; i < tokenCount; i++) {
        printf("Token: %-15s Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD:    printf("Keyword\n"); break;
            case TOKEN_IDENTIFIER: printf("Identifier\n"); break;
            case TOKEN_NUMBER:     printf("Number\n"); break;
            case TOKEN_OPERATOR:   printf("Operator\n"); break;
            case TOKEN_SEPARATOR:  printf("Separator\n"); break;
            default:              printf("Unknown\n"); break;
        }
    }
}

void clearTokens() {
    tokenCount = 0;
}

int main() {
    char line[256];

    printf("Enter a line of C code (type 'exit' to quit):\n");
    while (1) {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        // Exit on command "exit"
        if (strcmp(line, "exit\n") == 0) {
            break;
        }

        clearTokens();
        tokenize(line);
        printTokens();
    }

    return 0;
}