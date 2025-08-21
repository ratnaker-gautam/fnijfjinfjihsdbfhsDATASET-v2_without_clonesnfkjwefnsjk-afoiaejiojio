//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_LINE_LENGTH 1000

char *tokens[MAX_TOKENS];
int num_tokens;

void split_line(char *line) {
    char *token;
    num_tokens = 0;
    token = strtok(line, " \t\n");
    while (token!= NULL && num_tokens < MAX_TOKENS) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " \t\n");
    }
}

int is_operator(char *token) {
    if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 ||
        strcmp(token, "*") == 0 || strcmp(token, "/") == 0) {
        return 1;
    } else {
        return 0;
    }
}

int is_keyword(char *token) {
    if (strcmp(token, "int") == 0 || strcmp(token, "float") == 0 ||
        strcmp(token, "double") == 0 || strcmp(token, "char") == 0 ||
        strcmp(token, "if") == 0 || strcmp(token, "else") == 0 ||
        strcmp(token, "while") == 0 || strcmp(token, "for") == 0 ||
        strcmp(token, "return") == 0) {
        return 1;
    } else {
        return 0;
    }
}

int is_identifier(char *token) {
    if (isalpha(token[0])) {
        return 1;
    } else {
        return 0;
    }
}

int is_number(char *token) {
    for (int i = 0; i < strlen(token); i++) {
        if (!isdigit(token[i]) && token[i]!= '.') {
            return 0;
        }
    }
    return 1;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s ", tokens[i]);
    }
    printf("\n");
}

int main() {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        split_line(line);
        if (num_tokens == 0) {
            continue;
        }
        if (is_keyword(tokens[0])) {
            printf("Keyword: %s\n", tokens[0]);
        } else if (is_identifier(tokens[0])) {
            printf("Identifier: %s\n", tokens[0]);
        } else if (is_number(tokens[0])) {
            printf("Number: %s\n", tokens[0]);
        } else if (is_operator(tokens[0])) {
            printf("Operator: %s\n", tokens[0]);
        } else {
            printf("Unknown token: %s\n", tokens[0]);
        }
        print_tokens();
    }
    return 0;
}