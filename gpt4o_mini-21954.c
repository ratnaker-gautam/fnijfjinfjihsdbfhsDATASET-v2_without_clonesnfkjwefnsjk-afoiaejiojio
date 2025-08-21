//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define TOKEN_SIZE 64

typedef enum {
    TOKEN_INVALID,
    TOKEN_IDENTIFIER,
    TOKEN_INTEGER,
    TOKEN_STRING,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_WHITESPACE,
    TOKEN_COMMENT
} TokenType;

typedef struct {
    TokenType type;
    char value[TOKEN_SIZE];
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int tokenCount;
} TokenList;

void initTokenList(TokenList *list) {
    list->tokenCount = 0;
}

void addToken(TokenList *list, TokenType type, const char *value) {
    if (list->tokenCount < MAX_TOKENS) {
        list->tokens[list->tokenCount].type = type;
        strncpy(list->tokens[list->tokenCount].value, value, TOKEN_SIZE);
        list->tokens[list->tokenCount].value[TOKEN_SIZE - 1] = '\0'; // Ensure null-termination
        list->tokenCount++;
    } else {
        printf("Token list full, unable to add more tokens.\n");
    }
}

void displayTokens(const TokenList *list) {
    for (int i = 0; i < list->tokenCount; i++) {
        printf("Token %d: Type: %d, Value: '%s'\n", i, list->tokens[i].type, list->tokens[i].value);
    }
}

int isKeyword(const char *word) {
    const char *keywords[] = {"int", "float", "char", "return", "if", "else", "while", "for", "void", "include"};
    for (int i = 0; i < sizeof(keywords) / sizeof(char*); i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // Is a keyword
        }
    }
    return 0; // Not a keyword
}

TokenType classifyToken(const char *token) {
    if (isdigit(token[0])) {
        return TOKEN_INTEGER;
    } else if (token[0] == '"' && token[strlen(token) - 1] == '"') {
        return TOKEN_STRING;
    } else if (isKeyword(token)) {
        return TOKEN_KEYWORD;
    } else if (isalpha(token[0])) {
        return TOKEN_IDENTIFIER;
    } else if (strchr("+-*/=;", token[0]) != NULL) {
        return TOKEN_OPERATOR;
    } else if (token[0] == '/' && token[1] == '/') {
        return TOKEN_COMMENT;
    }
    return TOKEN_INVALID;
}

void tokenize(const char *source, TokenList *list) {
    char *sourceCopy = strdup(source);
    char *token = strtok(sourceCopy, " \n\t");
    
    while (token != NULL) {
        TokenType type = classifyToken(token);
        addToken(list, type, token);
        token = strtok(NULL, " \n\t");
    }
    
    free(sourceCopy);
}

void parseFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return;
    }

    TokenList tokenList;
    initTokenList(&tokenList);

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        tokenize(line, &tokenList);
    }

    fclose(file);
    displayTokens(&tokenList);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <source_file.c>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parseFile(argv[1]);
    return EXIT_SUCCESS;
}