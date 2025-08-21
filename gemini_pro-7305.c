//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

typedef enum {
    TOKEN_EOF,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_PUNCTUATOR,
    TOKEN_KEYWORD
} token_type;

typedef struct {
    token_type type;
    char *value;
} token;

typedef struct {
    char *source;
    int length;
    int pos;
    token current_token;
} parser;

parser *parser_new(const char *source) {
    parser *p = malloc(sizeof(parser));
    if (p == NULL) {
        return NULL;
    }
    p->source = strdup(source);
    if (p->source == NULL) {
        free(p);
        return NULL;
    }
    p->length = strlen(p->source);
    p->pos = 0;
    p->current_token.type = TOKEN_EOF;
    p->current_token.value = NULL;
    return p;
}

void parser_free(parser *p) {
    if (p == NULL) {
        return;
    }
    free(p->source);
    free(p->current_token.value);
    free(p);
}

token *parser_next_token(parser *p) {
    if (p->pos >= p->length) {
        return &p->current_token;
    }
    char *start = p->source + p->pos;
    char *end = start;
    while (end < p->source + p->length && !isspace(*end)) {
        end++;
    }
    int length = end - start;
    p->current_token.value = malloc(length + 1);
    if (p->current_token.value == NULL) {
        return NULL;
    }
    memcpy(p->current_token.value, start, length);
    p->current_token.value[length] = '\0';
    if (isdigit(*start)) {
        p->current_token.type = TOKEN_NUMBER;
    } else if (isalpha(*start) || *start == '_') {
        p->current_token.type = TOKEN_IDENTIFIER;
    } else if (*start == '"') {
        p->current_token.type = TOKEN_STRING;
        start++;
        end = start;
        while (end < p->source + p->length && *end != '"') {
            end++;
        }
        length = end - start;
        p->current_token.value = malloc(length + 1);
        if (p->current_token.value == NULL) {
            return NULL;
        }
        memcpy(p->current_token.value, start, length);
        p->current_token.value[length] = '\0';
    } else {
        p->current_token.type = TOKEN_PUNCTUATOR;
    }
    p->pos = end - p->source;
    return &p->current_token;
}

int main() {
    char *source = "int main() { return 0; }";
    parser *p = parser_new(source);
    if (p == NULL) {
        return EXIT_FAILURE;
    }
    token *t;
    while ((t = parser_next_token(p)) != &p->current_token) {
        printf("type: %d, value: %s\n", t->type, t->value);
    }
    parser_free(p);
    return EXIT_SUCCESS;
}