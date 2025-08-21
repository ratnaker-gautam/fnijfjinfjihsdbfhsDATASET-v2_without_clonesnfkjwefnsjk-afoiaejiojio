//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define TOKEN_COUNT 5

typedef enum {
    TOKEN_INVALID,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SEMICOLON
} TokenType;

typedef struct {
    char value[MAX_LENGTH];
    TokenType type;
} Token;

void skipWhitespace(const char **src) {
    while (isspace(**src)) {
        (*src)++;
    }
}

Token nextToken(const char **src) {
    Token token;
    token.value[0] = '\0';
    token.type = TOKEN_INVALID;

    skipWhitespace(src);

    if (**src == '\0') {
        return token; // return invalid token
    }

    if (isalpha(**src)) {
        token.type = TOKEN_IDENTIFIER;
        size_t len = 0;
        while (isalnum(**src) || **src == '_') {
            token.value[len++] = *(*src)++;
        }
        token.value[len] = '\0';
    } else if (isdigit(**src)) {
        token.type = TOKEN_NUMBER;
        size_t len = 0;
        while (isdigit(**src)) {
            token.value[len++] = *(*src)++;
        }
        token.value[len] = '\0';
    } else if (strchr("+-*/", **src)) {
        token.type = TOKEN_OPERATOR;
        token.value[0] = *(*src)++;
        token.value[1] = '\0';
    } else if (**src == ';') {
        token.type = TOKEN_SEMICOLON;
        token.value[0] = *(*src)++;
        token.value[1] = '\0';
    }

    return token;
}

void parse(const char *src) {
    Token token;
    do {
        token = nextToken(&src);
        if (token.type == TOKEN_INVALID) {
            break;
        }
        printf("Token: %s Type: %d\n", token.value, token.type);
    } while (1);
}

int main() {
    const char *input = "int sum = 0; for(int i = 0; i < 10; i++) { sum += i; }";
    printf("Parsing input:\n%s\n\n", input);
    parse(input);
    return 0;
}