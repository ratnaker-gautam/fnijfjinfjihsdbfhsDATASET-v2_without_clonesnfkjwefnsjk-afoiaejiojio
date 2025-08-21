//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SYMBOL,
    TOKEN_STRING,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LINE_LENGTH];
} Token;

void tokenize(char *line, Token *tokens, int *token_count) {
    char *ptr = strtok(line, " ");
    *token_count = 0;

    while (ptr != NULL && *token_count < MAX_TOKENS) {
        Token token;
        
        // Handling keywords
        if (strcmp(ptr, "int") == 0 || strcmp(ptr, "float") == 0 || strcmp(ptr, "return") == 0) {
            token.type = TOKEN_KEYWORD;
        // Handling identifiers
        } else if (isalpha(ptr[0]) || ptr[0] == '_') {
            token.type = TOKEN_IDENTIFIER;
        // Handling numbers
        } else if (isdigit(ptr[0])) {
            token.type = TOKEN_NUMBER;
        // Handling operators
        } else if (strchr("+-*/%=<>!?&|", ptr[0]) != NULL) {
            token.type = TOKEN_OPERATOR;
        // Handling symbols
        } else if (strchr("(){}[],;", ptr[0]) != NULL) {
            token.type = TOKEN_SYMBOL;
        // Handling strings
        } else if (ptr[0] == '"' && ptr[strlen(ptr) - 1] == '"') {
            token.type = TOKEN_STRING;
        } else {
            token.type = TOKEN_UNKNOWN;
        }

        strcpy(token.value, ptr);
        tokens[(*token_count)++] = token;
        ptr = strtok(NULL, " ");
    }
}

void print_tokens(Token *tokens, int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        switch (tokens[i].type) {
            case TOKEN_KEYWORD:
                printf("[KEYWORD]: %s\n", tokens[i].value);
                break;
            case TOKEN_IDENTIFIER:
                printf("[IDENTIFIER]: %s\n", tokens[i].value);
                break;
            case TOKEN_NUMBER:
                printf("[NUMBER]: %s\n", tokens[i].value);
                break;
            case TOKEN_OPERATOR:
                printf("[OPERATOR]: %s\n", tokens[i].value);
                break;
            case TOKEN_SYMBOL:
                printf("[SYMBOL]: %s\n", tokens[i].value);
                break;
            case TOKEN_STRING:
                printf("[STRING]: %s\n", tokens[i].value);
                break;
            case TOKEN_UNKNOWN:
                printf("[UNKNOWN]: %s\n", tokens[i].value);
                break;
        }
    }
}

int main() {
    FILE *file = fopen("sample.c", "r");
    if (!file) {
        perror("Unable to open file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int token_count;

    while (fgets(line, sizeof(line), file)) {
        // Remove trailing newline
        line[strcspn(line, "\n")] = 0;
        
        tokenize(line, tokens, &token_count);
        print_tokens(tokens, token_count);
    }

    fclose(file);
    return EXIT_SUCCESS;
}