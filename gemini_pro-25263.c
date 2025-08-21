//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *type;
    char *value;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void error(char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(1);
}

void tokenize(char *input) {
    char *start = input;
    char *end;

    while (*input != '\0') {
        if (*input == ' ' || *input == '\t' || *input == '\n') {
            if (start != input) {
                end = input;
                tokens[num_tokens].type = strndup(start, end - start);
                tokens[num_tokens].value = strndup(start, end - start);
                num_tokens++;
            }
            start = input + 1;
        } else {
            input++;
        }
    }

    if (start != input) {
        end = input;
        tokens[num_tokens].type = strndup(start, end - start);
        tokens[num_tokens].value = strndup(start, end - start);
        num_tokens++;
    }
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].type, tokens[i].value);
    }
}

int main() {
    char input[1000];

    printf("Enter your input: ");
    fgets(input, sizeof(input), stdin);

    tokenize(input);
    print_tokens();

    return 0;
}