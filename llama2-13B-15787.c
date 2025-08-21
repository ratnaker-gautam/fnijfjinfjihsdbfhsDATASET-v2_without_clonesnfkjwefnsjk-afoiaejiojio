//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LENGTH 1024
#define TOKEN_COUNT 10

typedef struct {
    char *name;
    int value;
} token_t;

static void parse_token(char *str, token_t *tokens) {
    char *ptr = str;
    char *end = NULL;
    int i = 0;

    while (i < TOKEN_COUNT) {
        end = strchr(ptr, ' ');
        if (end == NULL) {
            end = strchr(ptr, '\n');
        }
        if (end != NULL) {
            *end = '\0';
            tokens[i].name = ptr;
            tokens[i].value = atoi(ptr);
            i++;
            ptr = end + 1;
        }
    }
}

static void parse_expression(char *str, token_t *tokens) {
    char *ptr = str;
    char *end = NULL;
    int i = 0;

    while (i < TOKEN_COUNT) {
        end = strchr(ptr, '(');
        if (end == NULL) {
            break;
        }
        *end = '\0';
        parse_token(ptr, tokens);
        ptr = end + 1;
        i++;
    }
}

int main() {
    char str[MAX_LENGTH] = "";
    token_t tokens[TOKEN_COUNT];

    // Read input from standard input
    while (fgets(str, MAX_LENGTH, stdin) != NULL) {
        parse_expression(str, tokens);
        printf("Tokens: ");
        for (int i = 0; i < TOKEN_COUNT; i++) {
            printf("%s: %d\n", tokens[i].name, tokens[i].value);
        }
        printf("\n");
    }

    return 0;
}