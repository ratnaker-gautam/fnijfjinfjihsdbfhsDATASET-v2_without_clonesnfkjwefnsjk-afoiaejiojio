//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} token_t;

void tokenize(char *line, token_t *tokens) {
    char *token = strtok(line, " ");
    int num_tokens = 0;

    while (token!= NULL && num_tokens < MAX_TOKENS) {
        tokens[num_tokens].name = strdup(token);
        token = strtok(NULL, " ");
        num_tokens++;
    }
}

void print_tokens(token_t *tokens) {
    int i;

    for (i = 0; i < MAX_TOKENS; i++) {
        if (tokens[i].name!= NULL) {
            printf("%s: %s\n", tokens[i].name, tokens[i].value);
        }
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    token_t tokens[MAX_TOKENS];
    FILE *fp;
    int num_tokens;

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        num_tokens = 0;
        tokenize(line, tokens);
        print_tokens(tokens);
    }

    fclose(fp);
    return 0;
}