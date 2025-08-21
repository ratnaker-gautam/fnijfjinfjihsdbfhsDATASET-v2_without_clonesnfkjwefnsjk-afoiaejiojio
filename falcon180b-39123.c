//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 256
#define MAX_TOKEN_LENGTH 64

typedef struct {
    char *value;
    int count;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }

    tokens[num_tokens].value = strdup(value);
    tokens[num_tokens].count = 1;
    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].value, tokens[i].count);
    }
}

int main() {
    FILE *fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            add_token(token);
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    print_tokens();

    return 0;
}