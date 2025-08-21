//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_TOKENS 100

typedef struct {
    char *value;
    int type;
} Token;

enum {
    NUMBER,
    VARIABLE,
    OPERATOR,
    KEYWORD,
    STRING
};

Token tokens[MAX_TOKENS];
int token_count = 0;

void add_token(char *value, int type) {
    if (token_count >= MAX_TOKENS) {
        printf("Error: Maximum tokens reached.\n");
        exit(1);
    }
    tokens[token_count].value = value;
    tokens[token_count].type = type;
    token_count++;
}

void print_tokens() {
    int i;
    for (i = 0; i < token_count; i++) {
        printf("%s (%d)\n", tokens[i].value, tokens[i].type);
    }
}

int is_operator(char *value) {
    if (strcmp(value, "+") == 0 || strcmp(value, "-") == 0 ||
        strcmp(value, "*") == 0 || strcmp(value, "/") == 0) {
        return 1;
    }
    return 0;
}

int main() {
    char input[100];
    int i = 0;
    while (fgets(input, 100, stdin)!= NULL) {
        char *token = strtok(input, " \t\n\r");
        while (token!= NULL) {
            if (isdigit(token[0])) {
                add_token(token, NUMBER);
            } else if (isalpha(token[0])) {
                add_token(token, VARIABLE);
            } else if (is_operator(token)) {
                add_token(token, OPERATOR);
            } else if (strcmp(token, "int") == 0 || strcmp(token, "float") == 0 ||
                       strcmp(token, "double") == 0 || strcmp(token, "char") == 0 ||
                       strcmp(token, "bool") == 0) {
                add_token(token, KEYWORD);
            } else if (token[0] == '"') {
                add_token(token, STRING);
            }
            token = strtok(NULL, " \t\n\r");
        }
        i++;
    }
    print_tokens();
    return 0;
}