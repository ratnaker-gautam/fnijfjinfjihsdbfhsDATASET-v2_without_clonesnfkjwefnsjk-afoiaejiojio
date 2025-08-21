//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>

#define MAX_TOKEN_LENGTH 64

typedef struct {
    char *name;
    char *value;
} token_t;

typedef struct {
    token_t *tokens;
    int num_tokens;
} metadata_t;

metadata_t *metadata_parse(const char *metadata_str) {
    metadata_t *metadata = malloc(sizeof(metadata_t));
    if (!metadata) {
        printf("Error: failed to allocate memory for metadata\n");
        return NULL;
    }

    metadata->num_tokens = 0;
    metadata->tokens = NULL;

    char *token_str = strdup(metadata_str);
    char *token = strtok(token_str, ",");

    while (token) {
        if (metadata->num_tokens >= MAX_TOKEN_LENGTH) {
            printf("Error: too many tokens\n");
            free(metadata);
            return NULL;
        }

        token_t *new_token = malloc(sizeof(token_t));
        if (!new_token) {
            printf("Error: failed to allocate memory for token\n");
            free(metadata);
            return NULL;
        }

        new_token->name = strdup(token);
        new_token->value = NULL;

        metadata->tokens = realloc(metadata->tokens, sizeof(token_t) * ++metadata->num_tokens);
        metadata->tokens[metadata->num_tokens - 1] = *new_token;

        token = strtok(NULL, ",");
    }

    free(token_str);

    return metadata;
}

void metadata_print(const metadata_t *metadata) {
    for (int i = 0; i < metadata->num_tokens; i++) {
        printf("%s: %s\n", metadata->tokens[i].name, metadata->tokens[i].value);
    }
}

void metadata_free(metadata_t *metadata) {
    for (int i = 0; i < metadata->num_tokens; i++) {
        free(metadata->tokens[i].name);
        free(metadata->tokens[i].value);
    }

    free(metadata->tokens);
    free(metadata);
}

int main() {
    char *metadata_str = "author: John Doe,title: The Adventures of Alice in Wonderland,date: 2022-02-02";

    metadata_t *metadata = metadata_parse(metadata_str);

    if (metadata) {
        metadata_print(metadata);
        metadata_free(metadata);
    }

    return 0;
}