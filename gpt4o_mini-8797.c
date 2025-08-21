//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50
#define MAX_LINE_LENGTH 256

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_OPERATOR,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

void printToken(Token token) {
    const char *typeNames[] = { 
        "Keyword", "Identifier", "Operator", 
        "Number", "String", "Unknown"
    };
    printf("Token Value: '%s', Type: %s\n", token.value, typeNames[token.type]);
}

int isKeyword(const char *token) {
    const char *keywords[] = { "int", "return", "if", "else", "while", "for", "void", "char", "float", "double" };
    for(int i = 0; i < 10; i++) {
        if(strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType classifyToken(const char *token) {
    if (isKeyword(token)) {
        return TOKEN_KEYWORD;
    } else if (sscanf(token, "%d", NULL) == 1) {
        return TOKEN_NUMBER;
    } else if (token[0] == '"' && token[strlen(token) - 1] == '"') {
        return TOKEN_STRING;
    } else if (strchr("+-*/=<>!&|", token[0])) {
        return TOKEN_OPERATOR;
    } else {
        return TOKEN_IDENTIFIER;
    }
}

void tokenizeLine(const char *line, Token tokens[], int *tokenCount) {
    char *lineCopy = strdup(line);
    char *token = strtok(lineCopy, " \t\n");
    while (token != NULL && *tokenCount < MAX_TOKENS) {
        Token newToken;
        strcpy(newToken.value, token);
        newToken.type = classifyToken(token);
        tokens[(*tokenCount)++] = newToken;
        token = strtok(NULL, " \t\n");
    }
    free(lineCopy);
}

void parseCode(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int tokenCount;

    while (fgets(line, sizeof(line), file)) {
        tokenCount = 0;
        tokenizeLine(line, tokens, &tokenCount);
        
        // Print tokens and their types
        for (int i = 0; i < tokenCount; i++) {
            printToken(tokens[i]);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename.c>\n", argv[0]);
        return 1;
    }

    parseCode(argv[1]);

    return 0;
}