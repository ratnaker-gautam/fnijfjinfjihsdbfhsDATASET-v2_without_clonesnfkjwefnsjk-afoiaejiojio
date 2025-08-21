//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *name;
    char *value;
} Token;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    char line[MAX_TOKEN_LEN];
    char *token;
    int num_tokens = 0;
    Token tokens[MAX_TOKENS];

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens.\n");
                fclose(fp);
                return 1;
            }

            if (strlen(token) >= MAX_TOKEN_LEN) {
                printf("Error: Token too long.\n");
                fclose(fp);
                return 1;
            }

            tokens[num_tokens].name = strdup(token);
            token = strtok(NULL, " ");
        }
        num_tokens++;
    }

    for (int i = 0; i < num_tokens; i++) {
        printf("Name: %s\nValue: %s\n\n", tokens[i].name, tokens[i].value);
    }

    fclose(fp);
    return 0;
}