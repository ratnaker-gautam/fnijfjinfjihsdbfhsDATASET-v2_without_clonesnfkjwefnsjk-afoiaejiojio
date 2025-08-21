//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *name;
    char *value;
} token_t;

int num_tokens = 0;
token_t tokens[MAX_TOKENS];

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens!\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <metadata-file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'.\n", argv[1]);
        return 1;
    }

    char line[MAX_TOKEN_LEN];
    char *token;
    char *name = NULL;
    char *value = NULL;
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(line, "=");
        if (token == NULL)
            continue;
        if (name!= NULL) {
            add_token(name, value);
            name = NULL;
            value = NULL;
        }
        if (strcmp(token, "name") == 0) {
            name = strdup(token);
        } else if (strcmp(token, "author") == 0 || strcmp(token, "title") == 0 || strcmp(token, "date") == 0) {
            value = strdup(token);
        }
    }
    if (name!= NULL) {
        add_token(name, value);
    }

    fclose(fp);

    printf("Number of tokens: %d\n", num_tokens);
    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d:\n", i);
        printf("  Name: %s\n", tokens[i].name);
        printf("  Value: %s\n", tokens[i].value);
    }

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].name);
        free(tokens[i].value);
    }

    return 0;
}