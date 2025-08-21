//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char *name;
    char *value;
} metadata_token;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    metadata_token tokens[MAX_TOKENS];
    int num_tokens = 0;

    char line[MAX_TOKEN_LENGTH];
    while (fgets(line, MAX_TOKEN_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Too many metadata tokens\n");
                fclose(file);
                return 1;
            }

            metadata_token *new_token = &tokens[num_tokens];
            new_token->name = strdup(token);
            new_token->value = NULL;

            token = strtok(NULL, " \t\n\r\f\v");
            if (token!= NULL) {
                new_token->value = strdup(token);
            }

            num_tokens++;
        }
    }

    fclose(file);

    printf("Filename: %s\n", argv[1]);
    for (int i = 0; i < num_tokens; i++) {
        metadata_token *token = &tokens[i];
        printf("Metadata token %d:\n", i);
        printf("  Name: %s\n", token->name);
        if (token->value!= NULL) {
            printf("  Value: %s\n", token->value);
        } else {
            printf("  No value\n");
        }
    }

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].name);
        if (tokens[i].value!= NULL) {
            free(tokens[i].value);
        }
    }

    return 0;
}