//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_LINE_SIZE 1024

typedef struct {
    char *token;
    int value;
} token_t;

void push_token(token_t *tokens, int num_tokens, char *token, int value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }

    tokens[num_tokens].token = strdup(token);
    tokens[num_tokens].value = value;
    num_tokens++;
}

void print_tokens(token_t *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].token, tokens[i].value);
    }
}

void free_tokens(token_t *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].token);
    }
    free(tokens);
}

void parse_line(char *line, token_t *tokens) {
    char *token = strtok(line, " \n\t");
    while (token!= NULL) {
        if (strcmp(token, "+") == 0) {
            push_token(tokens, 0, "+", 1);
        } else if (strcmp(token, "-") == 0) {
            push_token(tokens, 0, "-", 1);
        } else if (strcmp(token, "*") == 0) {
            push_token(tokens, 0, "*", 2);
        } else if (strcmp(token, "/") == 0) {
            push_token(tokens, 0, "/", 2);
        } else if (strcmp(token, "=") == 0) {
            push_token(tokens, 0, "=", 0);
        } else if (isdigit(token[0])) {
            int value = atoi(token);
            push_token(tokens, 0, token, value);
        } else {
            printf("Error: Invalid token '%s'\n", token);
            exit(1);
        }
        token = strtok(NULL, " \n\t");
    }
}

int main() {
    char input_line[MAX_LINE_SIZE];
    token_t tokens[MAX_TOKENS];
    int num_tokens = 0;

    printf("Enter C syntax expressions, press Ctrl+D to finish:\n");
    while (fgets(input_line, MAX_LINE_SIZE, stdin)!= NULL) {
        parse_line(input_line, tokens);
        print_tokens(tokens, num_tokens);
        num_tokens = 0;
    }

    return 0;
}