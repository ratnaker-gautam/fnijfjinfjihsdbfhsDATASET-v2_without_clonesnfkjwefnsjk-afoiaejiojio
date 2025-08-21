//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define MAX_TOKENS 100

typedef struct {
    char *tokens[MAX_TOKENS];
    int count;
} TokenList;

void initialize_token_list(TokenList *list) {
    list->count = 0;
}

void add_token(TokenList *list, const char *token) {
    if (list->count < MAX_TOKENS) {
        list->tokens[list->count] = malloc(strlen(token) + 1);
        strcpy(list->tokens[list->count], token);
        list->count++;
    } else {
        printf("Token list is full\n");
    }
}

void free_token_list(TokenList *list) {
    for (int i = 0; i < list->count; i++) {
        free(list->tokens[i]);
    }
}

int is_identifier(const char *token) {
    if (!isalpha(token[0]) && token[0] != '_') {
        return 0;
    }
    for (int i = 1; token[i]; i++) {
        if (!isalnum(token[i]) && token[i] != '_') {
            return 0;
        }
    }
    return 1;
}

int is_number(const char *token) {
    for (int i = 0; token[i]; i++) {
        if (!isdigit(token[i])) {
            return 0;
        }
    }
    return 1;
}

void tokenize(const char *line, TokenList *list) {
    char *token;
    char *input_copy = strdup(line);
    
    token = strtok(input_copy, " \t\n");
    while (token) {
        add_token(list, token);
        token = strtok(NULL, " \t\n");
    }

    free(input_copy);
}

void parse_tokens(TokenList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("Token: %s, Type: ", list->tokens[i]);
        if (is_identifier(list->tokens[i])) {
            printf("Identifier\n");
        } else if (is_number(list->tokens[i])) {
            printf("Number\n");
        } else {
            printf("Unknown\n");
        }
    }
}

int main() {
    char line[MAX_LENGTH];
    TokenList tokenList;

    printf("C Syntax Parsing Example\n");
    printf("=========================\n");
    printf("Enter C code lines (type 'exit' to stop):\n");

    initialize_token_list(&tokenList);

    while (1) {
        printf("> ");
        if (!fgets(line, sizeof(line), stdin)) {
            break; // Break on input error
        }
        if (strncmp(line, "exit", 4) == 0) {
            break;
        }

        tokenize(line, &tokenList);
        parse_tokens(&tokenList);
        free_token_list(&tokenList);
        initialize_token_list(&tokenList);
    }

    free_token_list(&tokenList);
    printf("Exiting the C Syntax Parser.\n");
    return 0;
}