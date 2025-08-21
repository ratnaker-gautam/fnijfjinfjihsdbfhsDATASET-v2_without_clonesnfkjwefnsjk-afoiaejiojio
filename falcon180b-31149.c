//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct token {
    char *name;
    char *value;
} token_t;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_TOKEN_LENGTH];
    char *token;
    token_t tokens[MAX_TOKENS];
    int num_tokens = 0;

    if (argc!= 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_TOKEN_LENGTH, fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens\n");
                fclose(fp);
                return 1;
            }
            tokens[num_tokens].name = strdup(token);
            token = strtok(NULL, " ");
            if (token!= NULL) {
                tokens[num_tokens].value = strdup(token);
            } else {
                tokens[num_tokens].value = NULL;
            }
            num_tokens++;
        }
    }

    fclose(fp);

    printf("Name\tValue\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s\t%s\n", tokens[i].name, tokens[i].value);
    }

    return 0;
}