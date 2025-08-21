//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *name;
    char *value;
} metadata_t;

typedef struct {
    metadata_t **tokens;
    int token_count;
} metadata_list_t;

void init_metadata_list(metadata_list_t *list) {
    list->tokens = (metadata_t **)malloc(MAX_TOKENS * sizeof(metadata_t *));
    list->token_count = 0;
}

void add_metadata(metadata_list_t *list, char *name, char *value) {
    if (list->token_count >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        return;
    }

    metadata_t *token = (metadata_t *)malloc(sizeof(metadata_t));
    token->name = strdup(name);
    token->value = strdup(value);

    list->tokens[list->token_count++] = token;
}

void print_metadata(metadata_list_t *list) {
    for (int i = 0; i < list->token_count; i++) {
        metadata_t *token = list->tokens[i];
        printf("%s: %s\n", token->name, token->value);
    }
}

void free_metadata_list(metadata_list_t *list) {
    for (int i = 0; i < list->token_count; i++) {
        metadata_t *token = list->tokens[i];
        free(token->name);
        free(token->value);
        free(token);
    }
    free(list->tokens);
}

int main() {
    metadata_list_t metadata_list;
    init_metadata_list(&metadata_list);

    char line[MAX_TOKEN_LENGTH];
    while (fgets(line, MAX_TOKEN_LENGTH, stdin)!= NULL) {
        char *token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        char *name = strtok(NULL, ":");
        if (name == NULL) {
            printf("Error: Invalid metadata format.\n");
            continue;
        }

        char *value = strtok(NULL, ":");
        if (value == NULL) {
            printf("Error: Invalid metadata format.\n");
            continue;
        }

        add_metadata(&metadata_list, name, value);
    }

    print_metadata(&metadata_list);

    free_metadata_list(&metadata_list);

    return 0;
}