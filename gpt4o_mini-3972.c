//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_TOKENS 50

typedef struct {
    char *tokens[MAX_TOKENS];
    int count;
} TokenList;

void initialize_token_list(TokenList *list) {
    list->count = 0;
    for (int i = 0; i < MAX_TOKENS; i++) {
        list->tokens[i] = NULL;
    }
}

void free_token_list(TokenList *list) {
    for (int i = 0; i < list->count; i++) {
        free(list->tokens[i]);
    }
}

void tokenize_line(const char *line, TokenList *list) {
    char *token = strtok((char *)line, " \t\n");
    
    while (token != NULL && list->count < MAX_TOKENS) {
        list->tokens[list->count] = (char *)malloc(strlen(token) + 1);
        strcpy(list->tokens[list->count], token);
        list->count++;
        token = strtok(NULL, " \t\n");
    }
}

void print_tokens(const TokenList *list) {
    printf("Tokens:\n");
    for (int i = 0; i < list->count; i++) {
        printf("[%d]: %s\n", i, list->tokens[i]);
    }
}

int is_keyword(const char *token) {
    const char *keywords[] = {
        "if", "else", "while", "return", "int", "float", "double", 
        "char", "void", "for", "break", "continue", "switch", "case"
    };
  
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1; // is a keyword
        }
    }
    return 0; // not a keyword
}

int is_identifier(const char *token) {
    if (!isalpha(token[0]) && token[0] != '_') return 0;
    for (int i = 1; token[i] != '\0'; i++) {
        if (!isalnum(token[i]) && token[i] != '_') return 0;
    }
    return 1; // valid identifier
}

void analyze_tokens(const TokenList *list) {
    printf("\nAnalysis Results:\n");
    for (int i = 0; i < list->count; i++) {
        if (is_keyword(list->tokens[i])) {
            printf("Keyword: %s\n", list->tokens[i]);
        } else if (is_identifier(list->tokens[i])) {
            printf("Identifier: %s\n", list->tokens[i]);
        } else if (isdigit(list->tokens[i][0])) {
            printf("Integer or Numeric: %s\n", list->tokens[i]);
        } else {
            printf("Operator/Symbol: %s\n", list->tokens[i]);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    TokenList token_list;

    initialize_token_list(&token_list);

    file = fopen("test.c", "r");
    if (file == NULL) {
        perror("Unable to open file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file)) {
        tokenize_line(line, &token_list);
    }

    fclose(file);

    print_tokens(&token_list);
    analyze_tokens(&token_list);
    free_token_list(&token_list);
    
    return EXIT_SUCCESS;
}