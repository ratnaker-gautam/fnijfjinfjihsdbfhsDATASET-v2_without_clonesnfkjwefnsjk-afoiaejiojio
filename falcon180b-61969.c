//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct token_t {
    char *name;
    char *value;
} token_t;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_TOKEN_LENGTH];
    char *tokens[MAX_TOKENS];
    int num_tokens = 0;

    while (fgets(line, MAX_TOKEN_LENGTH, file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens on line\n");
                return 1;
            }
            tokens[num_tokens++] = token;
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Filename: %s\n", argv[1]);
    printf("Number of tokens: %d\n", num_tokens);

    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s\n", i, tokens[i]);
    }

    return 0;
}