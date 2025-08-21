//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LEN 1024
#define MAX_TOKENS 100

typedef enum {
    TOKEN_VAR,
    TOKEN_FUNC,
    TOKEN_IF,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LEN];
} Token;

// Function to tokenize an input string based on spaces and semicolons
size_t tokenize(const char *input, Token *tokens) {
    size_t count = 0;
    char *str = strdup(input);
    char *token = strtok(str, " ;");

    while (token != NULL && count < MAX_TOKENS) {
        // Check for variable declaration
        if (strstr(token, "int") == token || strstr(token, "float") == token ||
            strstr(token, "char") == token) {
            tokens[count].type = TOKEN_VAR;
            strcpy(tokens[count].value, token);
        }
        // Check for function declaration
        else if (strchr(token, '(') != NULL && strchr(token, ')') != NULL) {
            tokens[count].type = TOKEN_FUNC;
            strcpy(tokens[count].value, token);
        }
        // Check for if statement
        else if (strcmp(token, "if") == 0) {
            tokens[count].type = TOKEN_IF;
            strcpy(tokens[count].value, token);
        }
        // Mark as unknown if it doesn't match
        else {
            tokens[count].type = TOKEN_UNKNOWN;
            strcpy(tokens[count].value, token);
        }
        count++;
        token = strtok(NULL, " ;");
    }

    free(str);
    return count;
}

// Function to print tokens
void printTokens(const Token *tokens, size_t count) {
    printf("Tokens parsed:\n");
    for (size_t i = 0; i < count; i++) {
        switch (tokens[i].type) {
            case TOKEN_VAR:
                printf("[VAR] %s\n", tokens[i].value);
                break;
            case TOKEN_FUNC:
                printf("[FUNC] %s\n", tokens[i].value);
                break;
            case TOKEN_IF:
                printf("[IF] %s\n", tokens[i].value);
                break;
            case TOKEN_UNKNOWN:
                printf("[UNKNOWN] %s\n", tokens[i].value);
                break;
        }
    }
}

int main() {
    char input[MAX_LEN];
    Token tokens[MAX_TOKENS];
    
    printf("Enter a C code snippet (max %d characters):\n", MAX_LEN - 1);
    fgets(input, MAX_LEN, stdin);
    
    // Removing newline character from the input
    input[strcspn(input, "\n")] = '\0';

    size_t tokenCount = tokenize(input, tokens);
    printTokens(tokens, tokenCount);

    return 0;
}