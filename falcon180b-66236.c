//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    int line;
} Token;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    char line[1024];
    int lineno = 1;
    int num_tokens = 0;
    Token tokens[MAX_TOKENS];

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens on line %d\n", lineno);
                exit(1);
            }
            tokens[num_tokens].name = strdup(token);
            tokens[num_tokens].line = lineno;
            num_tokens++;
            token = strtok(NULL, " \t\r\n");
        }
        lineno++;
    }

    fclose(fp);

    printf("Filename: %s\n", argv[1]);
    printf("Number of tokens: %d\n", num_tokens);

    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s (line %d)\n", i+1, tokens[i].name, tokens[i].line);
    }

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].name);
    }

    return 0;
}