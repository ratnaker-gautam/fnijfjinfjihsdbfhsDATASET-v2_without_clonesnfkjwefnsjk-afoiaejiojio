//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        exit(1);
    }

    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *token;
    char *delimiters = " \t\r\n\a";
    char *name = NULL;
    char *value = NULL;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        token = strtok(line, delimiters);
        while (token!= NULL) {
            if (name == NULL) {
                name = strdup(token);
            } else if (value == NULL) {
                value = strdup(token);
                add_token(name, value);
                name = NULL;
                value = NULL;
            } else {
                printf("Error: Invalid input format.\n");
                exit(1);
            }

            token = strtok(NULL, delimiters);
        }
    }

    if (name!= NULL || value!= NULL) {
        printf("Error: Invalid input format.\n");
        exit(1);
    }

    print_tokens();

    return 0;
}