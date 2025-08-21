//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char *name;
    char *value;
} token_t;

int main() {
    char *input = "GET / HTTP/1.1\r\nHost: www.example.com\r\nConnection: close\r\n\r\n";
    token_t tokens[MAX_TOKENS];
    int num_tokens = 0;

    char *token_start = input;
    char *token_end;
    char *token_value_start;
    char *token_value_end;

    while ((token_end = strstr(token_start, "\r\n"))!= NULL) {
        if (num_tokens >= MAX_TOKENS) {
            break;
        }

        token_value_start = token_start;
        while (token_value_start < token_end &&!isspace(*token_value_start)) {
            token_value_start++;
        }

        token_value_end = token_value_start;
        while (token_value_end < token_end && isspace(*token_value_end)) {
            token_value_end++;
        }

        if (token_value_start < token_value_end) {
            tokens[num_tokens].name = strndup(token_value_start, token_value_end - token_value_start);
            tokens[num_tokens].value = strndup(token_value_end + 2, MAX_TOKEN_LENGTH - 1);
            num_tokens++;
        }

        token_start = token_end + 2;
    }

    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }

    return 0;
}