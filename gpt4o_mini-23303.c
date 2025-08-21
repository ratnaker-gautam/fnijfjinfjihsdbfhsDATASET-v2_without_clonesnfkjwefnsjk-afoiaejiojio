//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SEMICOLON,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

const char* keywords[] = {
    "int", "float", "return", "if", "else", "for", "while", "void",
    NULL
};

int is_keyword(const char *token) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void tokenize(const char *input, Token tokens[], int *token_count) {
    const char *delimiters = " ,(){};\n";
    char *input_copy = strdup(input);
    char *token = strtok(input_copy, delimiters);
    
    while (token != NULL) {
        Token new_token;
        if (is_keyword(token)) {
            new_token.type = TOKEN_KEYWORD;
        } else if (isdigit(token[0])) {
            new_token.type = TOKEN_NUMBER;
        } else if (isalpha(token[0])) {
            new_token.type = TOKEN_IDENTIFIER;
        } else {
            new_token.type = TOKEN_UNKNOWN;
        }
        strncpy(new_token.value, token, MAX_TOKEN_LENGTH);
        tokens[(*token_count)++] = new_token;

        token = strtok(NULL, delimiters);
    }
    
    free(input_copy);
}

void print_tokens(const Token tokens[], int token_count) {
    for (int i = 0; i < token_count; i++) {
        switch (tokens[i].type) {
            case TOKEN_KEYWORD:
                printf("Keyword: %s\n", tokens[i].value);
                break;
            case TOKEN_IDENTIFIER:
                printf("Identifier: %s\n", tokens[i].value);
                break;
            case TOKEN_NUMBER:
                printf("Number: %s\n", tokens[i].value);
                break;
            case TOKEN_UNKNOWN:
                printf("Unknown: %s\n", tokens[i].value);
                break;
            case TOKEN_SEMICOLON:
                printf("Semicolon: %s\n", tokens[i].value);
                break;
            default:
                break;
        }
    }
}

int main() {
    const char *input = "int main() { int a = 5; float b = 10.5; return a + b; }";
    
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    tokenize(input, tokens, &token_count);
    print_tokens(tokens, token_count);

    return 0;
}