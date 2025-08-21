//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int count;
} TokenList;

// Function prototypes
void tokenize(char *input, TokenList *tokenList);
void parseTokens(TokenList *tokenList);
void printTokens(TokenList *tokenList);

int main() {
    char input[256];
    TokenList tokenList;

    printf("Welcome to C Syntax Parser!\n");
    printf("Please enter a C syntax line (e.g., int a = 5;): \n");
    
    // Read the input line
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from the input
    input[strcspn(input, "\n")] = 0;

    // Tokenize the input
    tokenize(input, &tokenList);
    
    // Print the tokens
    printf("The tokens extracted from your input are:\n");
    printTokens(&tokenList);

    // Parse the tokens
    printf("\nParsing the tokens...\n");
    parseTokens(&tokenList);

    return 0;
}

// Function to tokenize the input string
void tokenize(char *input, TokenList *tokenList) {
    char *token = strtok(input, " ");
    tokenList->count = 0;

    while (token != NULL && tokenList->count < MAX_TOKENS) {
        strncpy(tokenList->tokens[tokenList->count], token, MAX_TOKEN_LENGTH);
        tokenList->tokens[tokenList->count][MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null-termination
        tokenList->count++;
        token = strtok(NULL, " ");
    }
}

// Function to print all tokens
void printTokens(TokenList *tokenList) {
    for (int i = 0; i < tokenList->count; i++) {
        printf("Token %d: %s\n", i + 1, tokenList->tokens[i]);
    }
}

// Function to parse tokens
void parseTokens(TokenList *tokenList) {
    for (int i = 0; i < tokenList->count; i++) {
        if (strcmp(tokenList->tokens[i], "int") == 0 || 
            strcmp(tokenList->tokens[i], "float") == 0 ||
            strcmp(tokenList->tokens[i], "char") == 0) {
            printf("Found a data type: %s\n", tokenList->tokens[i]);
        } else if (strstr(tokenList->tokens[i], "=") != NULL) {
            printf("Found an assignment operator: %s\n", tokenList->tokens[i]);
        } else if (strcmp(tokenList->tokens[i], ";") == 0) {
            printf("Found a statement terminator: %s\n", tokenList->tokens[i]);
        } else {
            printf("Found identifier or literal: %s\n", tokenList->tokens[i]);
        }
    }

    // Additional parsing logic can be added here for more complex syntax rules
    printf("Parsing completed!\n");
}