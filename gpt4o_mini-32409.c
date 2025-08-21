//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_LINE_LENGTH 256
#define MAX_TOKENS 50

typedef enum {
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_DELIMITER,
    TOKEN_TYPE_LITERAL,
    TOKEN_TYPE_UNKNOWN
} TokenType;

const char *keywords[] = {
    "int", "float", "double", "char", "if", "else", 
    "while", "for", "return", "void", "struct", "typedef", 
    "include", "define", "break", "continue", "static", NULL
};

const char *delimiters = "(),;{}[]";
const char *operators = "+-*/%=";

typedef struct {
    char token[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

int is_keyword(const char *token) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType identify_token_type(const char *token) {
    if (is_keyword(token)) {
        return TOKEN_TYPE_KEYWORD;
    }
    if (isalpha(token[0])) {
        return TOKEN_TYPE_IDENTIFIER;
    }
    if (isdigit(token[0])) {
        return TOKEN_TYPE_LITERAL;
    }
    if (strchr(operators, token[0]) != NULL) {
        return TOKEN_TYPE_OPERATOR;
    }
    if (strchr(delimiters, token[0]) != NULL) {
        return TOKEN_TYPE_DELIMITER;
    }
    return TOKEN_TYPE_UNKNOWN;
}

void tokenize_line(char *line, Token *tokens, int *token_count) {
    char *token = strtok(line, " \t\n");
    while (token != NULL) {
        if (*token_count >= MAX_TOKENS) {
            printf("Token limit exceeded.\n");
            break;
        }
        strncpy(tokens[*token_count].token, token, MAX_TOKEN_LENGTH);
        tokens[*token_count].type = identify_token_type(token);
        (*token_count)++;
        token = strtok(NULL, " \t\n");
    }
}

void print_tokens(Token *tokens, int token_count) {
    printf("Parsed tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Token: %-15s Type: ", tokens[i].token);
        switch(tokens[i].type) {
            case TOKEN_TYPE_IDENTIFIER: printf("Identifier\n"); break;
            case TOKEN_TYPE_KEYWORD:    printf("Keyword\n"); break;
            case TOKEN_TYPE_OPERATOR:    printf("Operator\n"); break;
            case TOKEN_TYPE_DELIMITER:   printf("Delimiter\n"); break;
            case TOKEN_TYPE_LITERAL:     printf("Literal\n"); break;
            default:                     printf("Unknown\n"); break;
        }
    }
}

int main() {
    char *filename = "sample.c"; // Change this if you have a different source file
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    while (fgets(line, sizeof(line), file)) {
        tokenize_line(line, tokens, &token_count);
    }

    fclose(file);

    print_tokens(tokens, token_count);
    return EXIT_SUCCESS;
}