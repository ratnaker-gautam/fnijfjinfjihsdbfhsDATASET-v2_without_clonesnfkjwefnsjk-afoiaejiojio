//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 20

typedef enum {
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_NUMBER,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_SEMICOLON,
    TOKEN_TYPE_UNKNOWN
} TokenType;

const char *keywords[] = {
    "int", "float", "void", "return", "if", "else", "while", "for", "break", "continue", NULL
};

typedef struct {
    char name[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

Token tokens[MAX_TOKENS];
int tokenCount = 0;

void addToken(const char *name, TokenType type) {
    if (tokenCount >= MAX_TOKENS) {
        fprintf(stderr, "Error: Too many tokens\n");
        exit(EXIT_FAILURE);
    }
    strcpy(tokens[tokenCount].name, name);
    tokens[tokenCount].type = type;
    tokenCount++;
}

int isKeyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // It's a keyword
        }
    }
    return 0; // Not a keyword
}

void parseLine(const char *line) {
    char *token = strtok(line, " \t\n");
    while (token != NULL) {
        TokenType type = TOKEN_TYPE_UNKNOWN;

        if (isKeyword(token)) {
            type = TOKEN_TYPE_KEYWORD;
        } else if (sscanf(token, "%d", NULL) == 1) {
            type = TOKEN_TYPE_NUMBER;
        } else if (strchr("+-*/=;", token[0]) != NULL) {
            type = TOKEN_TYPE_OPERATOR;
            if (token[0] == ';') {
                type = TOKEN_TYPE_SEMICOLON;
            }
        } else {
            type = TOKEN_TYPE_IDENTIFIER;
        }

        addToken(token, type);
        token = strtok(NULL, " \t\n");
    }
}

void printTokens() {
    for (int i = 0; i < tokenCount; i++) {
        const char *typeStr;
        switch (tokens[i].type) {
            case TOKEN_TYPE_IDENTIFIER: typeStr = "Identifier"; break;
            case TOKEN_TYPE_KEYWORD: typeStr = "Keyword"; break;
            case TOKEN_TYPE_NUMBER: typeStr = "Number"; break;
            case TOKEN_TYPE_OPERATOR: typeStr = "Operator"; break;
            case TOKEN_TYPE_SEMICOLON: typeStr = "Semicolon"; break;
            default: typeStr = "Unknown"; break;
        }
        printf("Token: %s, Type: %s\n", tokens[i].name, typeStr);
    }
}

int main() {
    char line[256];

    printf("Enter C code (type 'exit' to quit):\n");
    while (1) {
        printf("> ");
        if (!fgets(line, sizeof(line), stdin)) {
            break; // EOF or error
        }
        if (strcmp(line, "exit\n") == 0) {
            break; // Exit command
        }

        // Clear the previous tokens
        tokenCount = 0;

        // Parse the line
        parseLine(line);
        
        // Print the tokens
        printTokens();
    }

    return 0;
}