//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

struct token {
    char *value;
    int type;
};

struct token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *value, int type) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached\n");
        exit(1);
    }
    tokens[num_tokens].value = value;
    tokens[num_tokens].type = type;
    num_tokens++;
}

void print_tokens() {
    int i;
    for (i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].value, tokens[i].type);
    }
}

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_TOKEN_LENGTH];
    char *token;
    int type = 0;

    if (argc < 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LENGTH, fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            add_token(token, type);
            type++;
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    print_tokens();

    return 0;
}