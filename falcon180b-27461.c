//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *token;
    int token_len;
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int num_tokens;
} Resume;

void init_resume(Resume *r) {
    r->num_tokens = 0;
}

void add_token(Resume *r, char *token, int token_len) {
    if (r->num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    r->tokens[r->num_tokens] = (Token) {
       .token = malloc(token_len + 1),
       .token_len = token_len
    };
    strncpy(r->tokens[r->num_tokens].token, token, token_len);
    r->tokens[r->num_tokens].token[token_len] = '\0';
    r->num_tokens++;
}

void print_resume(Resume *r) {
    for (int i = 0; i < r->num_tokens; i++) {
        printf("%s\n", r->tokens[i].token);
    }
}

int main() {
    Resume r;
    init_resume(&r);
    char line[100];
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        int len = strlen(line);
        if (len == 0 || line[len - 1]!= '\n') {
            printf("Error: Invalid input\n");
            exit(1);
        }
        line[--len] = '\0';
        char *token = strtok(line, " ");
        while (token!= NULL) {
            int token_len = strlen(token);
            if (token_len == 0) {
                printf("Error: Empty token\n");
                exit(1);
            }
            add_token(&r, token, token_len);
            token = strtok(NULL, " ");
        }
    }
    print_resume(&r);
    return 0;
}