//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int token_len;
    int line_num;
    int col_num;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *token, int token_len, int line_num, int col_num) {
    if (num_tokens >= MAX_TOKENS) {
        fprintf(stderr, "Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].token = malloc(token_len + 1);
    if (tokens[num_tokens].token == NULL) {
        fprintf(stderr, "Error: Out of memory\n");
        exit(1);
    }
    strncpy(tokens[num_tokens].token, token, token_len);
    tokens[num_tokens].token[token_len] = '\0';
    tokens[num_tokens].token_len = token_len;
    tokens[num_tokens].line_num = line_num;
    tokens[num_tokens].col_num = col_num;
    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%d:%d:%d:%s\n", tokens[i].line_num, tokens[i].col_num, tokens[i].token_len, tokens[i].token);
    }
}

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *token;
    int line_num = 1;
    int col_num = 0;
    int in_comment = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        col_num = 0;
        token = strtok(line, " \t\n");
        while (token!= NULL) {
            if (in_comment) {
                col_num += strlen(token) + 1;
            } else {
                add_token(token, strlen(token), line_num, col_num);
            }
            col_num += strlen(token) + 1;
            token = strtok(NULL, " \t\n");
        }
        line_num++;
    }

    fclose(fp);

    print_tokens();

    return 0;
}