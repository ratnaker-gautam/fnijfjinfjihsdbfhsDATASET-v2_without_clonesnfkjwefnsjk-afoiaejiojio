//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 10

typedef struct Token {
    char *name;
    int value;
    struct Token *next;
} Token;

Token *parse_resume(char *resume) {
    char **tokens = NULL;
    int n_tokens = 0;
    Token *head = NULL;

    // Tokenize the resume
    tokens = strtok(resume, ",");
    n_tokens = 0;
    while (tokens[n_tokens] != NULL) {
        n_tokens++;
    }

    // Create a linked list of tokens
    head = malloc(sizeof(Token));
    head->name = strdup(tokens[0]);
    head->value = atoi(tokens[1]);
    head->next = NULL;

    // Add remaining tokens to the list
    for (int i = 1; tokens[i] != NULL; i++) {
        Token *new_token = malloc(sizeof(Token));
        new_token->name = strdup(tokens[i]);
        new_token->value = atoi(tokens[i + 1]);
        new_token->next = NULL;
        head->next = new_token;
        head = new_token;
    }

    return head;
}

int main() {
    char *resume = "John Doe, 123 Main St, New York, NY 10001, (123) 456-7890, john.doe@example.com\n"
                        "Jane Doe, 456 Oak Ave, Los Angeles, CA 90023, (456) 789-0123, jane.doe@example.com";

    Token *head = parse_resume(resume);

    // Print the list of tokens
    for (Token *token = head; token; token = token->next) {
        printf("Name: %s, Value: %d\n", token->name, token->value);
    }

    return 0;
}