//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

// Token data structure
typedef struct {
    char *value;
    int length;
} Token;

// Function prototypes
void tokenize(char *input, Token *tokens);
void print_tokens(Token *tokens);

int main() {
    char input[1000];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    // Get input from user
    printf("Enter your resume:\n");
    fgets(input, 1000, stdin);

    // Tokenize input
    tokenize(input, tokens);

    // Print tokens
    printf("Tokens:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s\n", tokens[i].value);
    }

    return 0;
}

// Tokenizes input string into an array of tokens
void tokenize(char *input, Token *tokens) {
    int i = 0;
    char *token_start = input;
    char *token_end = input;

    // Loop through input string
    while (*token_end!= '\0') {
        // Check for whitespace
        if (isspace(*token_end)) {
            // Add current token to array
            tokens[i].value = strndup(token_start, token_end - token_start);
            tokens[i].length = token_end - token_start;
            i++;

            // Move to next token
            token_start = token_end + 1;
        } else {
            // Check for maximum token length
            if (token_end - token_start >= MAX_TOKEN_LENGTH) {
                // Add current token to array
                tokens[i].value = strndup(token_start, MAX_TOKEN_LENGTH - 1);
                tokens[i].length = MAX_TOKEN_LENGTH - 1;
                i++;

                // Move to next token
                token_start = token_end + 1;
            } else {
                // Move to next character
                token_end++;
            }
        }
    }

    // Add last token to array
    tokens[i].value = strndup(token_start, token_end - token_start);
    tokens[i].length = token_end - token_start;
    i++;
}

// Prints tokens
void print_tokens(Token *tokens) {
    for (int i = 0; i < MAX_TOKENS; i++) {
        if (tokens[i].value!= NULL) {
            printf("%s\n", tokens[i].value);
        } else {
            break;
        }
    }
}