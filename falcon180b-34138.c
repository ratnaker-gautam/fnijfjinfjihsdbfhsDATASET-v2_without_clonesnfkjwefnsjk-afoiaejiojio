//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *name;
    char *value;
} token_t;

int num_tokens = 0;
token_t tokens[MAX_TOKENS];

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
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
    char line[MAX_TOKEN_LEN];
    char *word;
    char delim[] = " \t\n\r\f\v";

    while (fgets(line, MAX_TOKEN_LEN, stdin)!= NULL) {
        word = strtok(line, delim);
        while (word!= NULL) {
            if (strlen(word) > 0) {
                add_token(word, "");
            }
            word = strtok(NULL, delim);
        }
    }

    print_tokens();

    return 0;
}