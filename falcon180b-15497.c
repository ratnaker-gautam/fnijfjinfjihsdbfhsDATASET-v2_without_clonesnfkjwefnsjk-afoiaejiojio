//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    int value;
} Token;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1024];
    char *token;
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: too many tokens.\n");
                exit(1);
            }
            tokens[num_tokens].name = strdup(token);
            tokens[num_tokens].value = 0;
            num_tokens++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    printf("Number of tokens: %d\n", num_tokens);

    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].name, tokens[i].value);
    }

    return 0;
}