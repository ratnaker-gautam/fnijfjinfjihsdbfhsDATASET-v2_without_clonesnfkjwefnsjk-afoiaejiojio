//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 100

// Enumeration to define different types of tokens
typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_CONSTANT,
    TOKEN_OPERATOR,
    TOKEN_UNKNOWN,
    TOKEN_END
} TokenType;

// Structure to hold the token information
typedef struct {
    char value[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

// Function to check if a string is a keyword in C
int is_keyword(const char *str) {
    const char *keywords[] = {
        "int", "float", "double", "char", "return", "if", 
        "else", "while", "for", "switch", "case", "break", 
        "continue", "void", "sizeof", "typedef", "struct", 
        "union", "static", "extern"
    };
    int num_keywords = sizeof(keywords) / sizeof(char *);
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to categorize a single token
TokenType categorize_token(const char *token) {
    if (is_keyword(token)) {
        return TOKEN_KEYWORD;
    } else if (isdigit(token[0])) {
        return TOKEN_CONSTANT;
    } else if (isalpha(token[0]) || token[0] == '_') {
        return TOKEN_IDENTIFIER;
    } else if (strchr("+-*/=<>!&|", token[0]) != NULL) {
        return TOKEN_OPERATOR;
    }
    return TOKEN_UNKNOWN;
}

// Function to tokenize the input string
int tokenize(const char *input, Token *tokens) {
    char temp[MAX_INPUT_SIZE];
    strcpy(temp, input);
    char *pch;
    int token_count = 0;

    pch = strtok(temp, " \n\t(){};,."); // Delimiters for tokenization
    while (pch != NULL && token_count < MAX_NUM_TOKENS) {
        strcpy(tokens[token_count].value, pch);
        tokens[token_count].type = categorize_token(pch);
        token_count++;
        pch = strtok(NULL, " \n\t(){};,."); // Continue tokenizing
    }
    tokens[token_count].type = TOKEN_END; // Mark the end of tokens
    return token_count;
}

// Function to print the tokens
void print_tokens(Token *tokens, int count) {
    printf("Tokens:\n");
    for (int i = 0; i < count; i++) {
        if (tokens[i].type == TOKEN_END) {
            break;
        }
        printf("Value: '%s', Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD:
                printf("KEYWORD");
                break;
            case TOKEN_IDENTIFIER:
                printf("IDENTIFIER");
                break;
            case TOKEN_CONSTANT:
                printf("CONSTANT");
                break;
            case TOKEN_OPERATOR:
                printf("OPERATOR");
                break;
            default:
                printf("UNKNOWN");
                break;
        }
        printf("\n");
    }
}

// Main function to read input and tokenize it
int main() {
    char input[MAX_INPUT_SIZE];
    Token tokens[MAX_NUM_TOKENS];
    
    printf("Enter a C code snippet (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }
        
        // Check for the exit command
        if (strcmp(input, "exit\n") == 0) {
            break;
        }
        
        int token_count = tokenize(input, tokens);
        print_tokens(tokens, token_count);
    }

    return 0;
}