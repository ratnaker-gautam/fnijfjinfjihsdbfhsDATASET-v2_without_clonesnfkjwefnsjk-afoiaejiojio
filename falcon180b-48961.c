//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *token;
    char *value;
} token_t;

void init_tokens(token_t tokens[]) {
    int i;
    for (i = 0; i < MAX_TOKENS; i++) {
        tokens[i].token = NULL;
        tokens[i].value = NULL;
    }
}

void add_token(token_t tokens[], int count, char *token, char *value) {
    if (count >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        exit(1);
    }
    tokens[count].token = strdup(token);
    tokens[count].value = strdup(value);
    count++;
}

void print_tokens(token_t tokens[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s: %s\n", tokens[i].token, tokens[i].value);
    }
}

int main() {
    FILE *fp;
    char line[1024];
    char *token, *value;
    int count = 0;
    token_t tokens[MAX_TOKENS];

    init_tokens(tokens);

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            value = strtok(NULL, ":");
            if (value == NULL) {
                printf("Error: Invalid line format.\n");
                exit(1);
            }
            add_token(tokens, count, token, value);
            token = strtok(NULL, ":");
        }
        count++;
    }

    fclose(fp);

    print_tokens(tokens, count);

    return 0;
}