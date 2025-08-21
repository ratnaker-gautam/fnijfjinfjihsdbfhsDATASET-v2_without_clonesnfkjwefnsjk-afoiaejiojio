//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Token types
typedef enum {
    TOKEN_EOF,
    TOKEN_IDENT,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_OPERATOR,
    TOKEN_DELIMITER,
    TOKEN_KEYWORD
} token_type;

// Token structure
typedef struct {
    token_type type;
    char *value;
} token;

// Lexer function
static token *lex(const char *input) {
    static int pos = 0;
    static int len = 0;
    static char *buf = NULL;
    if (!buf) {
        len = strlen(input);
        buf = malloc(len + 1);
        strcpy(buf, input);
    }
    if (pos >= len) {
        return NULL;
    }
    token *t = malloc(sizeof(token));
    t->value = buf + pos;
    if (isalpha(buf[pos])) {
        while (pos < len && (isalpha(buf[pos]) || isdigit(buf[pos]))) {
            pos++;
        }
        t->type = TOKEN_IDENT;
    } else if (isdigit(buf[pos])) {
        while (pos < len && isdigit(buf[pos])) {
            pos++;
        }
        t->type = TOKEN_NUMBER;
    } else if (buf[pos] == '"') {
        pos++;
        while (pos < len && buf[pos] != '"') {
            pos++;
        }
        t->type = TOKEN_STRING;
    } else if (strchr("+-*/%<>=", buf[pos])) {
        t->type = TOKEN_OPERATOR;
        pos++;
    } else if (strchr(";,(){}", buf[pos])) {
        t->type = TOKEN_DELIMITER;
        pos++;
    } else if (strchr("ifelsewhilefor", buf + pos)) {
        while (pos < len && (isalpha(buf[pos]) || isdigit(buf[pos]))) {
            pos++;
        }
        t->type = TOKEN_KEYWORD;
    } else {
        t->type = TOKEN_EOF;
    }
    return t;
}

// Parser function
static void parse(token *t) {
    if (!t) {
        return;
    }
    switch (t->type) {
        case TOKEN_IDENT:
            printf("Identifier: %s\n", t->value);
            break;
        case TOKEN_NUMBER:
            printf("Number: %s\n", t->value);
            break;
        case TOKEN_STRING:
            printf("String: %s\n", t->value);
            break;
        case TOKEN_OPERATOR:
            printf("Operator: %s\n", t->value);
            break;
        case TOKEN_DELIMITER:
            printf("Delimiter: %s\n", t->value);
            break;
        case TOKEN_KEYWORD:
            printf("Keyword: %s\n", t->value);
            break;
        case TOKEN_EOF:
            printf("End of file\n");
            break;
    }
    parse(lex(NULL));
}

int main() {
    char *input = "int main() { int a = 1; if (a == 1) { a++; } }";
    parse(lex(input));
    return 0;
}