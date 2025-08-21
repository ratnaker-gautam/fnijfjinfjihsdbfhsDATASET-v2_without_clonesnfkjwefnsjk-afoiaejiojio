//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *value;
    int length;
} Token;

int token_count = 0;
Token tokens[MAX_TOKENS];

void add_token(char *value, int length) {
    if (token_count >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[token_count].value = value;
    tokens[token_count].length = length;
    token_count++;
}

int main() {
    char input[MAX_TOKEN_LENGTH];
    char *token_value;
    int token_length;
    int i = 0;

    printf("Enter a C program:\n");
    fgets(input, MAX_TOKEN_LENGTH, stdin);

    token_value = strtok(input, " \t\n\r\f\v");
    while (token_value!= NULL) {
        token_length = strlen(token_value);
        if (token_length > MAX_TOKEN_LENGTH) {
            printf("Error: Token too long\n");
            exit(1);
        }
        add_token(token_value, token_length);
        token_value = strtok(NULL, " \t\n\r\f\v");
    }

    printf("Tokens:\n");
    for (i = 0; i < token_count; i++) {
        printf("%s (%d)\n", tokens[i].value, tokens[i].length);
    }

    return 0;
}