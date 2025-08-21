//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_TOKENS 128

typedef struct {
    char *tokens[MAX_TOKENS];
    int count;
} TokenList;

TokenList initTokenList() {
    TokenList list;
    list.count = 0;
    for(int i = 0; i < MAX_TOKENS; i++) {
        list.tokens[i] = NULL;
    }
    return list;
}

void freeTokenList(TokenList *list) {
    for(int i = 0; i < list->count; i++) {
        free(list->tokens[i]);
    }
}

void tokenize(char *input, TokenList *list) {
    char *token = strtok(input, " ");
    while(token != NULL && list->count < MAX_TOKENS) {
        list->tokens[list->count] = malloc(strlen(token) + 1);
        strcpy(list->tokens[list->count], token);
        list->count++;
        token = strtok(NULL, " ");
    }
}

void printTokens(TokenList *list) {
    printf("Tokens:\n");
    for(int i = 0; i < list->count; i++) {
        printf("  [%d]: %s\n", i, list->tokens[i]);
    }
}

int isIdentifier(const char *token) {
    if (!isalpha(token[0]) && token[0] != '_') {
        return 0;
    }
    for (int i = 1; token[i] != '\0'; i++) {
        if (!isalnum(token[i]) && token[i] != '_') {
            return 0;
        }
    }
    return 1;
}

int isKeyword(const char *token) {
    const char *keywords[] = {
        "int", "float", "char", "double",
        "if", "else", "while", "for",
        "return", "void", "break", "continue"
    };
    for (int i = 0; i < sizeof(keywords)/sizeof(keywords[0]); i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void parseTokens(TokenList *list) {
    printf("Parsing Tokens:\n");
    for(int i = 0; i < list->count; i++) {
        if (isKeyword(list->tokens[i])) {
            printf("Keyword: %s\n", list->tokens[i]);
        } else if (isIdentifier(list->tokens[i])) {
            printf("Identifier: %s\n", list->tokens[i]);
        } else {
            printf("Unknown Token: %s\n", list->tokens[i]);
        }
    }
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a line of C code:\n");
    
    if (fgets(input, sizeof(input), stdin) == NULL) {
        perror("Error reading input");
        return EXIT_FAILURE;
    }
    
    // Strip the newline character if it exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
    
    TokenList tokenList = initTokenList();
    tokenize(input, &tokenList);
    printTokens(&tokenList);
    parseTokens(&tokenList);
    
    freeTokenList(&tokenList);
    
    return EXIT_SUCCESS;
}