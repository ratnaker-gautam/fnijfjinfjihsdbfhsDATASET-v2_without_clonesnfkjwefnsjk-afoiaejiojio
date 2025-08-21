//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 20

typedef struct {
    char *value;
    int line_number;
} Token;

void add_token(Token *tokens, int *count, char *line, int line_number) {
    int i = 0;
    while (i < *count && strcmp(tokens[i].value, line)!= 0) {
        i++;
    }
    if (i == *count) {
        tokens[*count].value = strdup(line);
        tokens[*count].line_number = line_number;
        (*count)++;
    }
}

void print_tokens(Token *tokens, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s (%d)\n", tokens[i].value, tokens[i].line_number);
    }
}

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    Token tokens[MAX_TOKENS];
    int count = 0;

    fp = fopen("program.c", "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        int line_number = 1;
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            add_token(tokens, &count, token, line_number);
            token = strtok(NULL, " \t\n\r\f\v");
            line_number++;
        }
    }

    fclose(fp);

    print_tokens(tokens, count);

    return 0;
}