//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define TOKEN_SIZE 64
#define DELIM " \t\r\n"

typedef struct Token {
    char value[TOKEN_SIZE];
    struct Token *next;
} Token;

Token* create_token(const char* value) {
    Token* new_token = (Token*)malloc(sizeof(Token));
    if (new_token) {
        strncpy(new_token->value, value, TOKEN_SIZE);
        new_token->next = NULL;
    }
    return new_token;
}

void free_tokens(Token* head) {
    while (head) {
        Token* temp = head;
        head = head->next;
        free(temp);
    }
}

Token* tokenize(const char* line) {
    Token* head = NULL;
    Token* tail = NULL;

    char* token = strtok(strdup(line), DELIM);
    while (token) {
        Token* new_token = create_token(token);
        if (!head) {
            head = tail = new_token;
        } else {
            tail->next = new_token;
            tail = new_token;
        }
        token = strtok(NULL, DELIM);
    }
    return head;
}

void parse_expression(Token* tokens) {
    while (tokens) {
        if (strcmp(tokens->value, "+") == 0) {
            printf("Found addition operator: %s\n", tokens->value);
        } else if (strcmp(tokens->value, "-") == 0) {
            printf("Found subtraction operator: %s\n", tokens->value);
        } else if (strcmp(tokens->value, "*") == 0) {
            printf("Found multiplication operator: %s\n", tokens->value);
        } else if (strcmp(tokens->value, "/") == 0) {
            printf("Found division operator: %s\n", tokens->value);
        } else {
            printf("Found operand: %s\n", tokens->value);
        }
        tokens = tokens->next;
    }
}

int main(void) {
    char input[MAX_LEN];

    printf("Welcome to the Mind-Bending C Syntax Parser!\n");
    printf("Please enter a mathematical expression (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        if (!fgets(input, MAX_LEN, stdin)) {
            break;
        }

        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting parser. Goodbye!\n");
            break;
        }

        Token* tokens = tokenize(input);
        printf("Parsing expression...\n");
        parse_expression(tokens);
        free_tokens(tokens);
    }
    return 0;
}