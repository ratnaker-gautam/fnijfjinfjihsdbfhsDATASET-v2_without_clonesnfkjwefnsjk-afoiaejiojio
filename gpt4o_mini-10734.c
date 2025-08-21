//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

// Token types
typedef enum { 
    TOK_IDENTIFIER, 
    TOK_NUMBER, 
    TOK_OPERATOR, 
    TOK_KEYWORD, 
    TOK_SYMBOL, 
    TOK_UNKNOWN 
} TokenType;

// Struct for tokens
typedef struct {
    TokenType type;
    char value[MAX_LENGTH];
} Token;

// Function to check if a string is a keyword
int is_keyword(const char *str) {
    const char *keywords[] = {
        "int", "float", "double", "return", "void", "if", 
        "else", "for", "while", "break", "continue", 
        "switch", "case", "default", "sizeof", "typedef", NULL
    };
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1; // Found a keyword
        }
    }
    return 0;
}

// Function to classify tokens
Token classify_token(const char *str) {
    Token token;
    if (is_keyword(str)) {
        token.type = TOK_KEYWORD;
    } else if (isdigit(str[0])) {
        token.type = TOK_NUMBER;
    } else if (isalpha(str[0]) || str[0] == '_') {
        token.type = TOK_IDENTIFIER;
    } else {
        token.type = TOK_OPERATOR;
        if (strlen(str) == 1) {
            if (strchr("+-*/%=", str[0])) {
                token.type = TOK_OPERATOR;
            } else {
                token.type = TOK_UNKNOWN;
            }
        } else {
            token.type = TOK_UNKNOWN;
        }
    }
    strncpy(token.value, str, MAX_LENGTH - 1);
    token.value[MAX_LENGTH - 1] = '\0'; // Ensuring null-termination
    return token;
}

// Function to display tokens
void display_tokens(Token *tokens, int count) {
    printf("Tokens:\n");
    for (int i = 0; i < count; i++) {
        printf("Type: ");
        switch (tokens[i].type) {
            case TOK_IDENTIFIER: printf("IDENTIFIER"); break;
            case TOK_NUMBER:     printf("NUMBER"); break;
            case TOK_OPERATOR:   printf("OPERATOR"); break;
            case TOK_KEYWORD:    printf("KEYWORD"); break;
            case TOK_SYMBOL:     printf("SYMBOL"); break;
            default:             printf("UNKNOWN"); break;
        }
        printf(", Value: %s\n", tokens[i].value);
    }
}

// Main function to parse input
int main() {
    char *lines[MAX_LINES];
    char input[MAX_LENGTH];
    Token tokens[MAX_LINES];
    int token_count = 0;

    printf("Enter C code (max %d lines, end with EOF):\n", MAX_LINES);
    
    // Read multiline input until EOF
    for (int i = 0; i < MAX_LINES && fgets(input, MAX_LENGTH, stdin) != NULL; i++) {
        // Tokenize the line
        char *token_str = strtok(input, " \t\n");
        while (token_str != NULL) {
            Token token = classify_token(token_str);
            if (token.type != TOK_UNKNOWN) {
                tokens[token_count++] = token;
            }
            token_str = strtok(NULL, " \t\n");
        }
    }

    // Display the tokens collected
    display_tokens(tokens, token_count);
    
    return 0;
}