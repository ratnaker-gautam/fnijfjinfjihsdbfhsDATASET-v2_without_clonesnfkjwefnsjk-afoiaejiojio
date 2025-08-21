//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024
#define TOKEN_COUNT 16

typedef enum {
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_STRING,
    TOKEN_TYPE_NUMBER,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_LPAREN,
    TOKEN_TYPE_RPAREN,
    TOKEN_TYPE_LBRACE,
    TOKEN_TYPE_RBRACE,
    TOKEN_TYPE_EOF
} TokenType;

typedef struct {
    TokenType type;
    int line;
    int column;
    char value[1024];
} Token;

static Token tokens[TOKEN_COUNT];
static int token_count = 0;

void lex(char *buffer) {
    int i, j;

    for (i = 0; buffer[i] != '\0'; i++) {
        if (isspace(buffer[i])) {
            continue;
        }

        for (j = 0; j < TOKEN_COUNT; j++) {
            if (tokens[j].type == TOKEN_TYPE_EOF) {
                break;
            }
        }

        if (j == TOKEN_COUNT) {
            tokens[token_count].type = TOKEN_TYPE_IDENTIFIER;
            tokens[token_count].line = i;
            tokens[token_count].column = 0;
            strcpy(tokens[token_count].value, buffer + i);
            token_count++;
        }
    }
}

void parse() {
    int i, j;

    for (i = 0; i < token_count; i++) {
        if (tokens[i].type == TOKEN_TYPE_IDENTIFIER) {
            printf("Identifier: %s\n", tokens[i].value);
        } else if (tokens[i].type == TOKEN_TYPE_KEYWORD) {
            printf("Keyword: %s\n", tokens[i].value);
        } else if (tokens[i].type == TOKEN_TYPE_STRING) {
            printf("String: %s\n", tokens[i].value);
        } else if (tokens[i].type == TOKEN_TYPE_NUMBER) {
            printf("Number: %d\n", atoi(tokens[i].value));
        } else if (tokens[i].type == TOKEN_TYPE_OPERATOR) {
            printf("Operator: %c\n", tokens[i].value[0]);
        } else if (tokens[i].type == TOKEN_TYPE_LPAREN) {
            printf("Left Paren: %c\n", tokens[i].value[0]);
        } else if (tokens[i].type == TOKEN_TYPE_RPAREN) {
            printf("Right Paren: %c\n", tokens[i].value[0]);
        } else if (tokens[i].type == TOKEN_TYPE_LBRACE) {
            printf("Left Brace: %c\n", tokens[i].value[0]);
        } else if (tokens[i].type == TOKEN_TYPE_RBRACE) {
            printf("Right Brace: %c\n", tokens[i].value[0]);
        } else {
            printf("Unknown token: %c\n", tokens[i].value[0]);
        }
    }
}

int main() {
    char buffer[MAX_LINE_LENGTH];

    while (fgets(buffer, MAX_LINE_LENGTH, stdin) != NULL) {
        lex(buffer);
        parse();
    }

    return 0;
}