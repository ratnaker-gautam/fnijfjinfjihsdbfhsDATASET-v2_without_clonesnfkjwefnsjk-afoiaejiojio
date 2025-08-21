//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

struct token {
    char *name;
    char *value;
};

struct token *tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens!\n");
        return;
    }
    struct token *new_token = malloc(sizeof(struct token));
    new_token->name = strdup(name);
    new_token->value = strdup(value);
    tokens[num_tokens++] = new_token;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i]->name, tokens[i]->value);
    }
}

char *get_value(char *name) {
    for (int i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i]->name, name) == 0) {
            return tokens[i]->value;
        }
    }
    return NULL;
}

int main() {
    char line[1024];
    while (fgets(line, sizeof(line), stdin)) {
        char *token = strtok(line, ":");
        while (token!= NULL) {
            char *name = strtok(token, " ");
            char *value = strtok(NULL, " ");
            if (name!= NULL && value!= NULL) {
                add_token(name, value);
            }
            token = strtok(NULL, ":");
        }
    }
    print_tokens();
    return 0;
}