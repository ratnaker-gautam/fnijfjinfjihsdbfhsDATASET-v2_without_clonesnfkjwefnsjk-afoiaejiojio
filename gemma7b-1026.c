//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1024

typedef struct Token {
    char *lexeme;
    int line_number;
    struct Token *next;
} Token;

Token *tokenize(char *source) {
    Token *head = NULL;
    char *p = source;
    char **tokens = malloc(MAX_TOKENS * sizeof(char *));
    int i = 0;

    while (p) {
        char *token = strpbrk(p, "(),{}[]|\\,.+-*/");
        if (token) {
            tokens[i++] = token;
            *token = '\0';
            Token *new_token = malloc(sizeof(Token));
            new_token->lexeme = strdup(tokens[i - 1]);
            new_token->line_number = 1;
            new_token->next = head;
            head = new_token;
        } else {
            tokens[i++] = p;
            *p = '\0';
            Token *new_token = malloc(sizeof(Token));
            new_token->lexeme = strdup(tokens[i - 1]);
            new_token->line_number = 1;
            new_token->next = head;
            head = new_token;
        }
        p = token ? token + 1 : NULL;
    }

    free(tokens);

    return head;
}

int main() {
    char *source = "This is a sample text with some keywords, like if and else, and a few operators, +, -, *, /, and %.";
    Token *tokens = tokenize(source);

    printf("Tokens:\n");
    for (Token *t = tokens; t; t = t->next) {
        printf("Lexeme: %s, Line Number: %d\n", t->lexeme, t->line_number);
    }

    return 0;
}