//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct token {
    char *value;
    int count;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens = 0;

void init_tokens() {
    int i;
    for (i = 0; i < MAX_TOKENS; i++) {
        tokens[i].value = NULL;
        tokens[i].count = 0;
    }
    num_tokens = 0;
}

void add_token(char *value) {
    int i;
    for (i = 0; i < num_tokens; i++) {
        if (strcasecmp(tokens[i].value, value) == 0) {
            tokens[i].count++;
            return;
        }
    }
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: too many tokens!\n");
        exit(1);
    }
    tokens[num_tokens].value = strdup(value);
    tokens[num_tokens].count = 1;
    num_tokens++;
}

void print_tokens() {
    int i;
    for (i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].value, tokens[i].count);
    }
}

int main() {
    int i;
    char *input_str = NULL;
    size_t input_len = 0;

    init_tokens();

    while (1) {
        printf("Enter a string to analyze (or type 'quit' to exit):\n");
        if (getline(&input_str, &input_len, stdin) == -1) {
            printf("Error: getline() failed!\n");
            exit(1);
        }
        if (strcasecmp(input_str, "quit") == 0) {
            break;
        }
        add_token(input_str);
    }

    print_tokens();

    return 0;
}