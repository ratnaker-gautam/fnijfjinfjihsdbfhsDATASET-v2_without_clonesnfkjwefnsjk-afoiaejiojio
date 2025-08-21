//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: beginner-friendly
/*
 * C Metadata Extractor Example Program
 *
 * This program demonstrates how to extract metadata from a C file.
 * It uses the <ctype.h> and <string.h> headers to parse the file and
 * extract the relevant information.
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_TOKEN_LEN 100
#define MAX_TOKENS 100

// Token structure
struct Token {
    char type;
    char value[MAX_TOKEN_LEN];
};

// Tokenizer function
void tokenize(char *str, struct Token *tokens, int *num_tokens) {
    int i = 0;
    char *token = strtok(str, " ");
    while (token != NULL && i < MAX_TOKENS) {
        tokens[i].type = token[0];
        strcpy(tokens[i].value, &token[1]);
        token = strtok(NULL, " ");
        i++;
    }
    *num_tokens = i;
}

// Print token function
void print_token(struct Token *token) {
    printf("%c %s\n", token->type, token->value);
}

// Print token array function
void print_tokens(struct Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        print_token(&tokens[i]);
    }
}

// Main function
int main() {
    char str[] = "int main() { printf(\"Hello, World!\"); return 0; }";
    struct Token tokens[MAX_TOKENS];
    int num_tokens;
    tokenize(str, tokens, &num_tokens);
    print_tokens(tokens, num_tokens);
    return 0;
}