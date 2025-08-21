//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int token_len;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *token, int token_len) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].token = malloc(token_len + 1);
    strncpy(tokens[num_tokens].token, token, token_len);
    tokens[num_tokens].token_len = token_len;
    num_tokens++;
}

int main() {
    char line[MAX_TOKEN_LEN];
    char *token;
    int token_len;
    int i;

    while (fgets(line, MAX_TOKEN_LEN, stdin)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            token_len = strlen(token);
            if (token_len > 0) {
                add_token(token, token_len);
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    printf("Number of tokens: %d\n", num_tokens);

    for (i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].token, tokens[i].token_len);
    }

    return 0;
}