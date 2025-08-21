//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 32
#define TOKEN_SEP " \t\r\n"

typedef struct token_t {
    char *name;
    int line;
    int col;
} token_t;

static void parse_token(char *input, token_t *token) {
    char *ptr = input;
    int i = 0;

    while (isspace(ptr[i]) || ptr[i] == '\0') {
        i++;
    }

    token->name = ptr;
    token->line = i + 1;
    token->col = 1;

    while (!isspace(ptr[i]) && ptr[i] != '\0') {
        i++;
    }

    token->name[i - 1] = '\0';
}

static void parse_expression(char *input, token_t *tokens) {
    int i = 0;
    int j = 0;

    while (i < strlen(input)) {
        parse_token(input + i, tokens + j);

        if (tokens[j].name[0] == '(') {
            j++;
            i++;
            parse_expression(input + i, tokens + j);
            i += j;
            j = 0;
        } else if (tokens[j].name[0] == ')') {
            j--;
        }

        if (i == strlen(input)) {
            break;
        }

        i++;
    }
}

int main() {
    char input[] = "((3 + 5) * 2)";
    token_t tokens[5];

    parse_expression(input, tokens);

    for (int i = 0; i < 5; i++) {
        printf("%d: %s %d %d\n", tokens[i].line, tokens[i].name, tokens[i].col, tokens[i].name[0]);
    }

    return 0;
}