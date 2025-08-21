//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *token;
    int length;
} token_t;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_TOKEN_LENGTH];
    token_t tokens[MAX_TOKENS];
    int num_tokens = 0;

    while (fgets(line, MAX_TOKEN_LENGTH, fp)!= NULL) {
        int i = 0;
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: too many tokens\n");
                return 1;
            }
            tokens[num_tokens].token = strdup(token);
            tokens[num_tokens].length = strlen(token);
            num_tokens++;
            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);

    printf("Number of tokens: %d\n", num_tokens);
    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s\n", i, tokens[i].token);
    }

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].token);
    }

    return 0;
}