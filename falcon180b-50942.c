//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_SIZE 100

typedef struct token {
    char *name;
    int value;
} Token;

typedef struct {
    Token *tokens;
    int num_tokens;
} TokenList;

Token *create_token(char *name, int value) {
    Token *token = (Token *)malloc(sizeof(Token));
    token->name = strdup(name);
    token->value = value;
    return token;
}

void add_token(TokenList *list, Token *token) {
    if (list->num_tokens >= MAX_TOKENS) {
        printf("Error: too many tokens\n");
        exit(1);
    }
    list->tokens[list->num_tokens++] = *token;
}

void print_tokens(TokenList *list) {
    for (int i = 0; i < list->num_tokens; i++) {
        printf("%s = %d\n", list->tokens[i].name, list->tokens[i].value);
    }
}

Token *lookup_token(TokenList *list, char *name) {
    for (int i = 0; i < list->num_tokens; i++) {
        if (strcmp(list->tokens[i].name, name) == 0) {
            return &list->tokens[i];
        }
    }
    return NULL;
}

int main() {
    TokenList tokens;
    tokens.tokens = (Token *)malloc(MAX_TOKENS * sizeof(Token));
    tokens.num_tokens = 0;

    char *input = "cat = 4\n"
                  "dog = 3\n"
                  "cat = 2\n";

    char *token;
    while ((token = strtok(input, "\n"))!= NULL) {
        char *name = strtok(token, " =");
        int value = atoi(strtok(NULL, " "));

        Token *t = lookup_token(&tokens, name);
        if (t == NULL) {
            t = create_token(name, value);
            add_token(&tokens, t);
        } else {
            t->value = value;
        }
    }

    print_tokens(&tokens);

    free(tokens.tokens);
    return 0;
}