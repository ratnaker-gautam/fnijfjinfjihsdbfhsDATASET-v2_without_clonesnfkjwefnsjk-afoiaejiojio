//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int token_len;
    int line_num;
} Token;

int num_tokens = 0;
Token tokens[MAX_TOKENS];

void add_token(char *token, int token_len, int line_num) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].token = malloc(token_len + 1);
    strncpy(tokens[num_tokens].token, token, token_len);
    tokens[num_tokens].token_len = token_len;
    tokens[num_tokens].line_num = line_num;
    num_tokens++;
}

void print_tokens() {
    printf("Tokens:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%d: %.*s\n", i, tokens[i].token_len, tokens[i].token);
    }
}

void parse_file(FILE *fp) {
    char line[MAX_TOKEN_LEN];
    int line_num = 1;
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
            len--;
        }
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            add_token(token, strlen(token), line_num);
            token = strtok(NULL, " \t\n\r\f\v");
        }
        line_num++;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }
    parse_file(fp);
    fclose(fp);
    print_tokens();
    return 0;
}