//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char *token;
    int length;
} Token;

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_TOKEN_LENGTH];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LENGTH, fp)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens\n");
                exit(1);
            }
            tokens[num_tokens].token = malloc(strlen(token) + 1);
            strcpy(tokens[num_tokens].token, token);
            tokens[num_tokens].length = strlen(token);
            num_tokens++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    printf("Number of tokens: %d\n", num_tokens);
    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s (%d characters)\n", i, tokens[i].token, tokens[i].length);
    }

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].token);
    }

    return 0;
}