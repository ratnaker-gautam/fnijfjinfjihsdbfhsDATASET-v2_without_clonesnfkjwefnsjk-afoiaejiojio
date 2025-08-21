//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKENS 128

// Enumeration for token types
typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_KEYWORD,
    TOKEN_OPERATOR,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_SYMBOL,
    TOKEN_UNKNOWN
} TokenType;

// Structure to hold a token
typedef struct {
    char value[MAX_LINE_LENGTH];
    TokenType type;
} Token;

// Array of keywords
const char *keywords[] = { 
    "int", "float", "double", "char", "if", "else", 
    "while", "for", "return", "void", "include"
};
const int num_keywords = sizeof(keywords) / sizeof(keywords[0]);

// Check if a string is a keyword
int is_keyword(const char *str) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Check if a character is an operator
int is_operator(char c) {
    return strchr("+-*/%=&|<>!", c) != NULL;
}

// Check if a character is a symbol
int is_symbol(char c) {
    return strchr("()[]{};,", c) != NULL;
}

// Extract tokens from a line
int tokenize_line(const char *line, Token *tokens) {
    int count = 0;
    char *temp_line = strdup(line);
    char *token_str = strtok(temp_line, " \t\n");

    while (token_str != NULL && count < MAX_TOKENS) {
        Token *current_token = &tokens[count];
        strcpy(current_token->value, token_str);

        // Determine the token type
        if (is_keyword(token_str)) {
            current_token->type = TOKEN_KEYWORD;
        } else if (isdigit(token_str[0])) {
            current_token->type = TOKEN_NUMBER;
        } else if (token_str[0] == '"') {
            current_token->type = TOKEN_STRING;
        } else if (is_operator(token_str[0])) {
            current_token->type = TOKEN_OPERATOR;
        } else if (is_symbol(token_str[0])) {
            current_token->type = TOKEN_SYMBOL;
        } else {
            current_token->type = TOKEN_IDENTIFIER;
        }

        count++;
        token_str = strtok(NULL, " \t\n");
    }

    free(temp_line);
    return count;
}

// Print tokens
void print_tokens(Token *tokens, int count) {
    for (int i = 0; i < count; i++) {
        const char *type_str;
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER: type_str = "IDENTIFIER"; break;
            case TOKEN_KEYWORD: type_str = "KEYWORD"; break;
            case TOKEN_OPERATOR: type_str = "OPERATOR"; break;
            case TOKEN_NUMBER: type_str = "NUMBER"; break;
            case TOKEN_STRING: type_str = "STRING"; break;
            case TOKEN_SYMBOL: type_str = "SYMBOL"; break;
            default: type_str = "UNKNOWN"; break;
        }
        printf("Token: %-20s Type: %s\n", tokens[i].value, type_str);
    }
}

// Main parsing function
int main() {
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];

    printf("C Syntax Parser\n");
    printf("Please enter your C code line by line (type 'exit' to quit):\n");

    while (1) {
        // Read a line of input
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;  // Stop if there's an error or EOF
        }
        
        // Exit command
        if (strcmp(line, "exit\n") == 0) {
            break;
        }

        // Tokenize the line
        int token_count = tokenize_line(line, tokens);
        
        // Print the tokens
        print_tokens(tokens, token_count);
    }

    return 0;
}