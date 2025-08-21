//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int token_len;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *token) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        exit(1);
    }
    tokens[num_tokens].token = strdup(token);
    tokens[num_tokens].token_len = strlen(token);
    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s\n", tokens[i].token);
    }
}

void parse_resume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        exit(1);
    }

    char line[MAX_TOKEN_LEN];
    char *token = NULL;
    int token_len = 0;

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        num_tokens = 0;
        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            add_token(token);
            token = strtok(NULL, " \t\r\n");
        }
        print_tokens();
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        exit(1);
    }

    parse_resume(argv[1]);

    return 0;
}