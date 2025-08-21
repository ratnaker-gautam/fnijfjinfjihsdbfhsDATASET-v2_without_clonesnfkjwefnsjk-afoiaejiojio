//Falcon-180B DATASET v1.0 Category: Error handling ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_TOKENS 10

typedef struct {
    char *value;
    int is_integer;
} Token;

void print_tokens(Token tokens[], int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s (is_integer: %d)\n", i, tokens[i].value, tokens[i].is_integer);
    }
}

int is_integer(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    FILE *input_file;
    char line[MAX_LINE_SIZE];
    char *token;
    int num_tokens = 0;
    Token tokens[MAX_TOKENS];

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens.\n");
                exit(1);
            }
            tokens[num_tokens].value = token;
            if (is_integer(token)) {
                tokens[num_tokens].is_integer = 1;
            } else {
                tokens[num_tokens].is_integer = 0;
            }
            num_tokens++;
            token = strtok(NULL, " ");
        }
    }

    fclose(input_file);

    print_tokens(tokens, num_tokens);

    return 0;
}