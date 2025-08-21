//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *str;
    int len;
} Token;

typedef struct {
    Token *tokens;
    int num_tokens;
} TokenList;

void init_token_list(TokenList *list) {
    list->num_tokens = 0;
    list->tokens = (Token *)malloc(MAX_TOKENS * sizeof(Token));
}

void add_token(TokenList *list, char *str, int len) {
    if (list->num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    list->tokens[list->num_tokens++] = (Token){.str = str,.len = len};
}

void print_token_list(TokenList *list) {
    for (int i = 0; i < list->num_tokens; i++) {
        printf("%s\n", list->tokens[i].str);
    }
}

int main() {
    char input[MAX_TOKEN_LEN];
    TokenList token_list;
    init_token_list(&token_list);

    while (fgets(input, MAX_TOKEN_LEN, stdin)!= NULL) {
        char *ptr = strtok(input, " \t\n\r\f\v");
        while (ptr!= NULL) {
            int len = strlen(ptr);
            if (len > MAX_TOKEN_LEN) {
                printf("Error: Token too long\n");
                exit(1);
            }
            add_token(&token_list, ptr, len);
            ptr = strtok(NULL, " \t\n\r\f\v");
        }
    }

    print_token_list(&token_list);

    free(token_list.tokens);
    return 0;
}