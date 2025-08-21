//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *name;
    char *value;
} metadata_token;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    metadata_token tokens[MAX_TOKENS];
    int num_tokens = 0;

    char line[MAX_TOKEN_LEN];
    while (fgets(line, MAX_TOKEN_LEN, file)!= NULL) {
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many metadata tokens.\n");
                fclose(file);
                return 1;
            }

            metadata_token *new_token = &tokens[num_tokens];
            new_token->name = strdup(token);

            token = strtok(NULL, " \t\r\n");
            if (token == NULL) {
                printf("Error: Missing value for metadata token.\n");
                fclose(file);
                return 1;
            }

            new_token->value = strdup(token);
            num_tokens++;

            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(file);

    // Print metadata tokens
    for (int i = 0; i < num_tokens; i++) {
        metadata_token *token = &tokens[i];
        printf("%s: %s\n", token->name, token->value);
    }

    return 0;
}