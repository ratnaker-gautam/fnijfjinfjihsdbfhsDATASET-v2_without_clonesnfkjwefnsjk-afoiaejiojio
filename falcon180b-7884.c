//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *str;
    int len;
} token_t;

void tokenize(char *line, token_t *tokens) {
    int i = 0;
    char *start = line;
    while (*start!= '\0' && i < MAX_TOKENS) {
        if (isspace(*start)) {
            *start = '\0';
            tokens[i].str = start;
            tokens[i].len = strlen(start);
            start += tokens[i].len + 1;
            i++;
        } else {
            start++;
        }
    }
    tokens[i].str = start;
    tokens[i].len = strlen(start);
}

void analyze(token_t *tokens) {
    int i = 0;
    while (tokens[i].str!= NULL) {
        printf("%s\n", tokens[i].str);
        i++;
    }
}

int main() {
    char line[MAX_TOKEN_LEN];
    token_t tokens[MAX_TOKENS];

    while (fgets(line, MAX_TOKEN_LEN, stdin)!= NULL) {
        tokenize(line, tokens);
        analyze(tokens);
    }

    return 0;
}