//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_LINE_LENGTH 1024

typedef enum {
    TOKEN_NONE,
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_OPERATOR,
    TOKEN_SYMBOL
} TokenType;

typedef struct {
    TokenType type;
    char *value;
} Token;

char *keywords[] = {
    "int", "float", "double", "char", "bool",
    "if", "else", "while", "for", "return",
    "break", "continue", "switch", "case", "default",
    "struct", "union", "enum", "typedef", "static",
    "extern", "register", "auto", "void", "volatile",
    "const", "restrict", "inline", "sizeof", "typedef"
};

TokenType get_token_type(char *token) {
    for (int i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return TOKEN_KEYWORD;
        }
    }
    return TOKEN_IDENTIFIER;
}

Token *get_token(char *line, int *index) {
    char *token = strtok(line, " \t\n\r\f\v");
    if (token == NULL) {
        return NULL;
    }
    Token *t = (Token *) malloc(sizeof(Token));
    t->type = get_token_type(token);
    t->value = strdup(token);
    *index += strlen(token) + 1;
    return t;
}

void free_token(Token *token) {
    free(token->value);
    free(token);
}

void print_token(Token *token) {
    if (token->type == TOKEN_KEYWORD) {
        printf("<%s> ", token->value);
    } else if (token->type == TOKEN_IDENTIFIER) {
        printf("<%s> ", token->value);
    } else if (token->type == TOKEN_NUMBER) {
        printf("<%s> ", token->value);
    } else if (token->type == TOKEN_STRING) {
        printf("\"%s\" ", token->value);
    } else if (token->type == TOKEN_OPERATOR) {
        printf("<%s> ", token->value);
    } else if (token->type == TOKEN_SYMBOL) {
        printf("<%s> ", token->value);
    }
}

void parse_line(char *line) {
    int index = 0;
    Token *token = get_token(line, &index);
    while (token!= NULL) {
        print_token(token);
        free_token(token);
        token = get_token(line, &index);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        parse_line(line);
    }
    return 0;
}