//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: too many tokens\n");
        return;
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

void print_tokens() {
    int i;
    for (i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }
}

int main() {
    char line[1024];
    char *token_name, *token_value;
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        token_name = strtok(line, ":");
        if (token_name == NULL) {
            printf("Error: invalid line format\n");
            continue;
        }
        token_value = strtok(NULL, "\n");
        if (token_value == NULL) {
            printf("Error: invalid line format\n");
            continue;
        }
        add_token(token_name, token_value);
    }
    print_tokens();
    return 0;
}