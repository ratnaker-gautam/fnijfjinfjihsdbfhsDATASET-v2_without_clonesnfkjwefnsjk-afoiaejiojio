//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *name;
    char *value;
} token_t;

int num_tokens = 0;
token_t tokens[MAX_TOKENS];

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

void print_tokens() {
    printf("Tokens:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s = %s\n", tokens[i].name, tokens[i].value);
    }
}

int main() {
    char line[MAX_TOKEN_LEN];
    while (fgets(line, MAX_TOKEN_LEN, stdin)!= NULL) {
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            char *equal_pos = strchr(token, '=');
            if (equal_pos == NULL) {
                printf("Error: invalid token format\n");
                exit(1);
            }
            *equal_pos = '\0';
            char *name = token;
            char *value = equal_pos + 1;
            add_token(name, value);
            token = strtok(NULL, " \t\r\n");
        }
    }
    print_tokens();
    return 0;
}