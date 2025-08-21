//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *token;
    int length;
} Token;

typedef struct {
    int num_tokens;
    Token tokens[MAX_TOKENS];
} Resume;

void add_token(Resume *r, char *token) {
    if (r->num_tokens >= MAX_TOKENS) {
        printf("Error: maximum number of tokens reached.\n");
        exit(1);
    }
    r->tokens[r->num_tokens].token = token;
    r->tokens[r->num_tokens].length = strlen(token);
    r->num_tokens++;
}

int main() {
    FILE *fp;
    char line[1000];
    char *token;
    Resume r = {0};

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            add_token(&r, token);
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Name: %s\n", r.tokens[0].token);
    printf("Email: %s\n", r.tokens[1].token);
    printf("Phone: %s\n", r.tokens[2].token);
    printf("Address: %s\n", r.tokens[3].token);

    return 0;
}