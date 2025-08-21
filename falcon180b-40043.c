//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 32

typedef struct {
    char *name;
    int value;
} token_t;

int num_tokens = 0;
token_t tokens[MAX_TOKENS];

void add_token(char *name, int value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = value;
    num_tokens++;
}

int get_token_value(char *name) {
    for (int i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i].name, name) == 0) {
            return tokens[i].value;
        }
    }
    printf("Error: Undefined token '%s'\n", name);
    exit(1);
}

int main() {
    add_token("cat", 1);
    add_token("dog", 2);
    add_token("bird", 3);

    char input[MAX_TOKEN_LEN];
    while (fgets(input, MAX_TOKEN_LEN, stdin)!= NULL) {
        char *token = strtok(input, " ");
        while (token!= NULL) {
            int value = get_token_value(token);
            printf("%d ", value);
            token = strtok(NULL, " ");
        }
        printf("\n");
    }

    return 0;
}