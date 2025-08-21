//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int token_len;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *str, int len) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].token = (char *)malloc(len + 1);
    strncpy(tokens[num_tokens].token, str, len);
    tokens[num_tokens].token_len = len;
    num_tokens++;
}

void print_tokens() {
    printf("Tokens:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].token, tokens[i].token_len);
    }
}

int main() {
    FILE *fp;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    while ((read = getline(&line, &len, fp))!= -1) {
        char *token = strtok(line, ",.-");
        while (token!= NULL) {
            add_token(token, strlen(token));
            token = strtok(NULL, ",.-");
        }
    }

    fclose(fp);
    print_tokens();

    return 0;
}