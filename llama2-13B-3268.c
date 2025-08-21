//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_SYMBOLS 32

// Structure to store token information
typedef struct {
    char *token;      // Token string
    int token_len;    // Token length
    int symbol;      // Symbol associated with the token
} token_t;

// Function to parse the input string and store tokens in a list
void parse_input(char *input, token_t *tokens) {
    char *ptr = input;
    char *token_start = NULL;
    char *token_end = NULL;
    int i = 0;

    // Loop through the input string
    while ((ptr = strchr(ptr, ' ')) != NULL) {
        // Check if the current character is a space
        if (ptr[0] == ' ') {
            // If it is, store the previous token and move to the next one
            if (token_start != NULL) {
                tokens[i].token = token_start;
                tokens[i].token_len = ptr - token_start;
                tokens[i].symbol = symbol_lookup(token_start);
                i++;
                token_start = NULL;
            }
        } else {
            // If it's not a space, store the current character as the start of the token
            token_start = ptr;
        }
    }

    // Store the final token
    if (token_start != NULL) {
        tokens[i].token = token_start;
        tokens[i].token_len = ptr - token_start;
        tokens[i].symbol = symbol_lookup(token_start);
    }
}

// Function to look up the symbol associated with a token
int symbol_lookup(char *token) {
    if (strcmp(token, " Plus") == 0) {
        return '+';
    } else if (strcmp(token, " Minus") == 0) {
        return '-';
    } else if (strcmp(token, " Times") == 0) {
        return '*';
    } else if (strcmp(token, " Divide") == 0) {
        return '/';
    } else {
        return -1;
    }
}

int main() {
    char input[] = "Plus 2 Times 3 Divide 4 Minus";
    token_t tokens[10];

    // Parse the input string
    parse_input(input, tokens);

    // Print the tokens and their symbols
    for (int i = 0; i < 10; i++) {
        printf("%s %c\n", tokens[i].token, tokens[i].symbol);
    }

    return 0;
}