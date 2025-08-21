//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

// Enum to categorize token types
typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_DELIMITER,
    TOKEN_UNKNOWN
} TokenType;

// Structure to represent a token
typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

// Function to check if a string is a keyword
int is_keyword(const char *str) {
    const char *keywords[] = {
        "int", "float", "double", "char", "void", 
        "if", "else", "while", "for", "return", 
        "break", "continue", "switch", "case", 
        "default", "sizeof", "typedef", "struct"
    };
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1; // It's a keyword
        }
    }
    return 0; // Not a keyword
}

// Function to classify tokens
TokenType classify_token(const char *token) {
    if (is_keyword(token)) return TOKEN_KEYWORD;
    if (strcmp(token, "+") == 0 || 
        strcmp(token, "-") == 0 || 
        strcmp(token, "*") == 0 || 
        strcmp(token, "/") == 0) return TOKEN_OPERATOR;
    if (isdigit(token[0])) return TOKEN_NUMBER;
    if (isalpha(token[0]) || token[0] == '_') return TOKEN_IDENTIFIER;
    return TOKEN_UNKNOWN;
}

// Function to tokenize input string
int tokenize(const char *input, Token tokens[]) {
    char *input_copy = strdup(input);
    char *token = strtok(input_copy, " \t\n;(),");
    int count = 0;

    while (token != NULL) {
        TokenType type = classify_token(token);
        strncpy(tokens[count].value, token, MAX_TOKEN_LENGTH);
        tokens[count].type = type;
        count++;
        token = strtok(NULL, " \t\n;(),");
    }

    free(input_copy);
    return count;
}

// Function to print tokens
void print_tokens(Token tokens[], int count) {
    for (int i = 0; i < count; i++) {
        const char *type_str;
        switch (tokens[i].type) {
            case TOKEN_KEYWORD: type_str = "Keyword"; break;
            case TOKEN_IDENTIFIER: type_str = "Identifier"; break;
            case TOKEN_NUMBER: type_str = "Number"; break;
            case TOKEN_OPERATOR: type_str = "Operator"; break;
            case TOKEN_DELIMITER: type_str = "Delimiter"; break;
            default: type_str = "Unknown"; break;
        }
        printf("Token: %-15s Type: %s\n", tokens[i].value, type_str);
    }
}

// Main function
int main() {
    char input[256];
    Token tokens[MAX_TOKENS];

    printf("Welcome to the C Syntax Parser!\n");
    printf("Enter a C code snippet (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Check for exit command
        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        int token_count = tokenize(input, tokens);
        print_tokens(tokens, token_count);
        printf("\n");
    }
  
    printf("Thank you for using the C Syntax Parser! Goodbye!\n");
    return 0;
}