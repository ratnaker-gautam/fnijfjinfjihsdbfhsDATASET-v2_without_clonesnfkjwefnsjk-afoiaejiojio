//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

typedef struct {
    char *key;
    char *value;
} Token;

void add_token(Token *tokens, int *count, char *key, char *value) {
    if (*count >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    tokens[*count].key = strdup(key);
    tokens[*count].value = strdup(value);
    (*count)++;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    int count = 0;
    Token tokens[MAX_TOKENS];
    char line[1024];

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (count >= MAX_TOKENS) {
                printf("Error: Too many tokens.\n");
                exit(1);
            }
            char *key = strdup(token);
            token = strtok(NULL, " \t\r\n");
            if (token == NULL) {
                printf("Error: Missing value for key '%s'.\n", key);
                exit(1);
            }
            char *value = strdup(token);
            add_token(tokens, &count, key, value);
        }
    }

    fclose(file);

    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", tokens[i].key, tokens[i].value);
    }

    for (int i = 0; i < count; i++) {
        free(tokens[i].key);
        free(tokens[i].value);
    }

    return 0;
}