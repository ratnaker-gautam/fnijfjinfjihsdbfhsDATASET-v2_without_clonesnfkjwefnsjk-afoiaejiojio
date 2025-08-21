//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *name;
    char *value;
} token;

int num_tokens = 0;
token tokens[MAX_TOKENS];

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }

    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);

    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }
}

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *token_name, *token_value;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open file\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token_name = strtok(line, ":");
        token_value = strtok(NULL, ":");

        if (token_name == NULL || token_value == NULL) {
            continue;
        }

        add_token(token_name, token_value);
    }

    fclose(fp);

    print_tokens();

    return 0;
}