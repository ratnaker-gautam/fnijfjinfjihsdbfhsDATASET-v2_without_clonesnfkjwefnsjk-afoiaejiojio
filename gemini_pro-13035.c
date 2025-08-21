//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LENGTH 100

typedef enum {
    TOKEN_TYPE_EOF,
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_NUMBER,
    TOKEN_TYPE_STRING,
    TOKEN_TYPE_PUNCTUATOR,
} token_type;

typedef struct {
    token_type type;
    char *value;
} token;

typedef struct {
    char *source;
    int current_index;
    token current_token;
} parser;

void parser_init(parser *p, char *source) {
    p->source = source;
    p->current_index = 0;
    p->current_token.type = TOKEN_TYPE_EOF;
    p->current_token.value = NULL;
}

void parser_next_token(parser *p) {
    while (p->source[p->current_index] != '\0') {
        char c = p->source[p->current_index];
        if (isspace(c)) {
            p->current_index++;
        } else if (isalpha(c)) {
            p->current_token.type = TOKEN_TYPE_IDENTIFIER;
            p->current_token.value = malloc(MAX_TOKEN_LENGTH);
            int i = 0;
            while (isalpha(c) || isdigit(c)) {
                p->current_token.value[i++] = c;
                p->current_index++;
                c = p->source[p->current_index];
            }
            p->current_token.value[i] = '\0';
            return;
        } else if (isdigit(c)) {
            p->current_token.type = TOKEN_TYPE_NUMBER;
            p->current_token.value = malloc(MAX_TOKEN_LENGTH);
            int i = 0;
            while (isdigit(c)) {
                p->current_token.value[i++] = c;
                p->current_index++;
                c = p->source[p->current_index];
            }
            p->current_token.value[i] = '\0';
            return;
        } else if (c == '"') {
            p->current_token.type = TOKEN_TYPE_STRING;
            p->current_token.value = malloc(MAX_TOKEN_LENGTH);
            int i = 0;
            p->current_index++;
            c = p->source[p->current_index];
            while (c != '"') {
                p->current_token.value[i++] = c;
                p->current_index++;
                c = p->source[p->current_index];
            }
            p->current_token.value[i] = '\0';
            p->current_index++;
            return;
        } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '>' || c == '<' || c == '=') {
            p->current_token.type = TOKEN_TYPE_OPERATOR;
            p->current_token.value = malloc(2);
            p->current_token.value[0] = c;
            p->current_token.value[1] = '\0';
            p->current_index++;
            return;
        } else if (c == '(' || c == ')' || c == '{' || c == '}' || c == '[' || c == ']' || c == ';' || c == ',') {
            p->current_token.type = TOKEN_TYPE_PUNCTUATOR;
            p->current_token.value = malloc(2);
            p->current_token.value[0] = c;
            p->current_token.value[1] = '\0';
            p->current_index++;
            return;
        } else {
            printf("Error: Unexpected character '%c' at index %d\n", c, p->current_index);
            exit(1);
        }
    }

    p->current_token.type = TOKEN_TYPE_EOF;
    p->current_token.value = NULL;
}

void parser_free_token(token *t) {
    if (t->value != NULL) {
        free(t->value);
    }
}

void parser_free(parser *p) {
    parser_free_token(&p->current_token);
}

int main() {
    char *source = "int main() { return 0; }";
    parser p;
    parser_init(&p, source);
    while (p.current_token.type != TOKEN_TYPE_EOF) {
        printf("Token: %s\n", p.current_token.value);
        parser_next_token(&p);
    }
    parser_free(&p);
    return 0;
}