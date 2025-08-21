//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKENS 100
#define MAX_CHARS 1000

typedef struct {
    char *value;
    bool is_literal;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens;

void add_token(char *value, bool is_literal) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].value = value;
    tokens[num_tokens].is_literal = is_literal;
    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s ", tokens[i].value);
    }
    printf("\n");
}

char *get_token_value(int index) {
    return tokens[index].value;
}

bool is_literal(int index) {
    return tokens[index].is_literal;
}

int main() {
    char input[MAX_CHARS];
    int i = 0;
    while (fgets(input, MAX_CHARS, stdin)!= NULL) {
        char *token = strtok(input, " \t\r\n");
        while (token!= NULL) {
            if (strlen(token) > 0) {
                add_token(token, false);
            }
            token = strtok(NULL, " \t\r\n");
        }
    }
    print_tokens();
    return 0;
}