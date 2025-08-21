//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int value;
} Token;

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *token;
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;
    int i;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(line, " ");

        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: too many tokens.\n");
                return 1;
            }

            tokens[num_tokens].token = strdup(token);
            tokens[num_tokens].value = 0;

            num_tokens++;

            token = strtok(NULL, " ");
        }
    }

    for (i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i].token, "cat") == 0) {
            tokens[i].value = 1;
        } else if (strcmp(tokens[i].token, "dog") == 0) {
            tokens[i].value = 2;
        } else if (strcmp(tokens[i].token, "bird") == 0) {
            tokens[i].value = 3;
        } else if (strcmp(tokens[i].token, "fish") == 0) {
            tokens[i].value = 4;
        }
    }

    fclose(fp);

    fp = fopen("output.txt", "w");

    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    for (i = 0; i < num_tokens; i++) {
        fprintf(fp, "%s %d\n", tokens[i].token, tokens[i].value);
    }

    fclose(fp);

    return 0;
}