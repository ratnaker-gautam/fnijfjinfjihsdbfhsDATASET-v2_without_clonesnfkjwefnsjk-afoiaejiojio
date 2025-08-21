//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_LINE_LEN 1000

char *tokens[MAX_TOKENS];
int num_tokens;

void tokenize(char *line) {
    char *token = strtok(line, " \t\n\r\f\v");
    int i = 0;

    while (token!= NULL) {
        if (i >= MAX_TOKENS) {
            printf("Too many tokens!\n");
            exit(1);
        }

        tokens[i] = token;
        i++;

        token = strtok(NULL, " \t\n\r\f\v");
    }

    num_tokens = i;
}

int is_keyword(char *token) {
    if (strcmp(token, "if") == 0 ||
        strcmp(token, "else") == 0 ||
        strcmp(token, "while") == 0 ||
        strcmp(token, "for") == 0 ||
        strcmp(token, "int") == 0 ||
        strcmp(token, "float") == 0 ||
        strcmp(token, "double") == 0 ||
        strcmp(token, "char") == 0 ||
        strcmp(token, "return") == 0) {
        return 1;
    } else {
        return 0;
    }
}

int is_identifier(char *token) {
    int i;

    for (i = 0; i < strlen(token); i++) {
        if (!isalpha(token[i])) {
            return 0;
        }
    }

    return 1;
}

int is_number(char *token) {
    int i;

    for (i = 0; i < strlen(token); i++) {
        if (!isdigit(token[i])) {
            return 0;
        }
    }

    return 1;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    int i;

    fp = fopen("example.c", "r");

    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        tokenize(line);

        for (i = 0; i < num_tokens; i++) {
            if (is_keyword(tokens[i])) {
                printf("%s ", tokens[i]);
            } else if (is_identifier(tokens[i])) {
                printf("%s ", tokens[i]);
            } else if (is_number(tokens[i])) {
                printf("%s ", tokens[i]);
            } else {
                printf("Invalid token: %s\n", tokens[i]);
            }
        }

        printf("\n");
    }

    fclose(fp);

    return 0;
}