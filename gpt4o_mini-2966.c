//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef enum {
    TOK_IDENTIFIER,
    TOK_NUMBER,
    TOK_OPERATOR,
    TOK_KEYWORD,
    TOK_SEMICOLON,
    TOK_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char *keywords[] = {
    "int", "return", "void", "if", "else", "for", "while", NULL
};

int is_keyword(const char* token) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType classify_token(const char* token) {
    if (isdigit(token[0])) {
        return TOK_NUMBER;
    }
    
    if (isalpha(token[0]) || token[0] == '_') {
        return is_keyword(token) ? TOK_KEYWORD : TOK_IDENTIFIER;
    }
    
    if (strchr("+-*/=<>!&|", token[0]) != NULL) {
        return TOK_OPERATOR;
    }
    
    if (strcmp(token, ";") == 0) {
        return TOK_SEMICOLON;
    }

    return TOK_UNKNOWN;
}

void tokenize(const char* line, Token* tokens, int* token_count) {
    char* copy_line = strdup(line);
    char* token = strtok(copy_line, " \t\n");
    
    while (token != NULL) {
        TokenType type = classify_token(token);
        strcpy(tokens[*token_count].value, token);
        tokens[*token_count].type = type;
        (*token_count)++;
        token = strtok(NULL, " \t\n");
    }
    
    free(copy_line);
}

void print_tokens(const Token* tokens, int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Value: %-10s Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOK_IDENTIFIER: printf("Identifier\n"); break;
            case TOK_NUMBER: printf("Number\n"); break;
            case TOK_OPERATOR: printf("Operator\n"); break;
            case TOK_KEYWORD: printf("Keyword\n"); break;
            case TOK_SEMICOLON: printf("Semicolon\n"); break;
            default: printf("Unknown\n");
        }
    }
}

int main() {
    char line[256];
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    printf("Enter C code lines (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        if (!fgets(line, sizeof(line), stdin)) {
            break; // Handle Ctrl+D
        }

        if (strncmp(line, "exit", 4) == 0) {
            break; // Exit command
        }

        token_count = 0; // Reset token count for each line
        tokenize(line, tokens, &token_count);
        print_tokens(tokens, token_count);
    }

    return 0;
}