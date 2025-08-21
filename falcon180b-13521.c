//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *token;
    int count;
} Token;

void tokenize(char *log, Token *tokens) {
    char *word = NULL;
    size_t len = 0;
    ssize_t read;
    int i = 0;

    while ((read = getline(&word, &len, log))!= -1) {
        char *token = strtok(word, " ");
        while (token!= NULL) {
            if (i >= MAX_TOKENS) {
                printf("Error: Too many tokens\n");
                exit(1);
            }
            tokens[i].token = strdup(token);
            tokens[i].count = 1;
            i++;
            token = strtok(NULL, " ");
        }
    }
}

void print_tokens(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].token, tokens[i].count);
    }
}

int main() {
    FILE *fp;
    char ch;
    char log[1000000];
    int len = 0;
    fp = fopen("example.log", "r");

    if (fp == NULL) {
        printf("Error: File not found\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        log[len++] = ch;
    }

    fclose(fp);
    Token tokens[MAX_TOKENS];
    tokenize(log, tokens);
    print_tokens(tokens, MAX_TOKENS);

    return 0;
}