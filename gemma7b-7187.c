//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100

typedef struct Token {
    char *lexeme;
    struct Token *next;
} Token;

Token *parse_syntax(char *source) {
    Token *head = NULL;
    char *p = source;
    char *token;
    int i = 0;

    while (p) {
        token = strtok(p, "(),,.[]{}");
        if (token) {
            head = insert_token(head, token);
            p = strchr(p, token[0]) + strlen(token);
            i++;
        } else {
            break;
        }
    }

    if (i == 0) {
        return NULL;
    }

    return head;
}

void insert_token(Token *head, char *token) {
    Token *new_token = malloc(sizeof(Token));
    new_token->lexeme = strdup(token);
    new_token->next = head;
    head = new_token;

    return head;
}

int main() {
    char *source = "The quick brown fox jumps over the lazy dog.";
    Token *head = parse_syntax(source);

    printf("Tokens:");
    for (Token *token = head; token; token = token->next) {
        printf(" %s", token->lexeme);
    }

    printf("\n");

    return 0;
}