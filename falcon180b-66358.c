//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *token;
    int count;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens;

void add_token(char *token) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].token = strdup(token);
    tokens[num_tokens].count = 1;
    num_tokens++;
}

int main() {
    char input_buffer[1000000];
    char *input_ptr;
    char *token;
    int i;

    while (fgets(input_buffer, sizeof(input_buffer), stdin)!= NULL) {
        input_ptr = input_buffer;
        while ((token = strtok(input_ptr, " \t\n\r\f\v"))!= NULL) {
            if (strlen(token) > MAX_TOKEN_LENGTH) {
                printf("Error: Token too long\n");
                exit(1);
            }
            add_token(token);
        }
    }

    for (i = 0; i < num_tokens; i++) {
        if (tokens[i].count > 1) {
            printf("%s: %d\n", tokens[i].token, tokens[i].count);
        }
    }

    return 0;
}