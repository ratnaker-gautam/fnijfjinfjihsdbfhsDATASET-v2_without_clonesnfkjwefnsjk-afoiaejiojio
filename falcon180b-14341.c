//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *value;
    int length;
} Token;

int num_tokens = 0;
Token tokens[MAX_TOKENS];

void add_token(char *value, int length) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].value = value;
    tokens[num_tokens].length = length;
    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].value, tokens[i].length);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file\n");
        exit(1);
    }

    char line[MAX_TOKEN_LENGTH];
    char *token_value = line;
    int token_length = 0;

    while (fgets(line, MAX_TOKEN_LENGTH, file)!= NULL) {
        token_length = strlen(line);
        if (token_value - line >= MAX_TOKEN_LENGTH - token_length) {
            printf("Error: token too long\n");
            exit(1);
        }
        strcpy(token_value, line);
        add_token(token_value, token_length);
        token_value += token_length + 1;
    }

    fclose(file);
    print_tokens();

    return 0;
}