//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char *tokens[MAX_TOKENS];
    int count;
} TokenList;

void initTokenList(TokenList *list) {
    list->count = 0;
}

void addToken(TokenList *list, const char *token) {
    if (list->count < MAX_TOKENS) {
        list->tokens[list->count] = malloc(strlen(token) + 1);
        strcpy(list->tokens[list->count], token);
        list->count++;
    }
}

void freeTokenList(TokenList *list) {
    for (int i = 0; i < list->count; i++) {
        free(list->tokens[i]);
    }
}

void printTokens(TokenList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("Token %d: %s\n", i + 1, list->tokens[i]);
    }
}

int isKeyword(const char *token) {
    const char *keywords[] = {
        "int", "void", "float", "char", "if", "else", "while", "for", "return", "break"
    };
    size_t num_keywords = sizeof(keywords) / sizeof(keywords[0]);

    for (size_t i = 0; i < num_keywords; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1; // Token is a keyword
        }
    }
    return 0; // Token is not a keyword
}

void parseLine(const char *line, TokenList *tokenList) {
    char *lineCopy = strdup(line);
    char *token = strtok(lineCopy, " \t\n");

    while (token != NULL) {
        addToken(tokenList, token);
        token = strtok(NULL, " \t\n");
    }
    free(lineCopy);
}

void analyzeTokens(TokenList *tokenList) {
    for (int i = 0; i < tokenList->count; i++) {
        if (isKeyword(tokenList->tokens[i])) {
            printf("%s is a keyword.\n", tokenList->tokens[i]);
        } else {
            printf("%s is a regular token.\n", tokenList->tokens[i]);
        }
    }
}

int main() {
    FILE *file = fopen("sample.c", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[256];
    TokenList tokenList;
    initTokenList(&tokenList);

    while (fgets(line, sizeof(line), file)) {
        parseLine(line, &tokenList);
    }
    
    fclose(file);
    
    printTokens(&tokenList);
    analyzeTokens(&tokenList);
    freeTokenList(&tokenList);

    return EXIT_SUCCESS;
}