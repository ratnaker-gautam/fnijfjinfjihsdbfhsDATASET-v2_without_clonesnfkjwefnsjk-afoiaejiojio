//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} metadata_token;

void parse_metadata(char *line, metadata_token *token) {
    char *delimiter = "=";
    char *name = strtok(line, delimiter);
    char *value = strtok(NULL, delimiter);

    if (name == NULL || value == NULL) {
        printf("Invalid metadata format\n");
        return;
    }

    token->name = strdup(name);
    token->value = strdup(value);
}

void print_metadata(metadata_token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    metadata_token tokens[MAX_TOKENS];
    int num_tokens = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (line[0] == '#' && strstr(line, "metadata")!= NULL) {
            parse_metadata(line, &tokens[num_tokens]);
            num_tokens++;
        }
    }

    fclose(file);

    if (num_tokens == 0) {
        printf("No metadata found\n");
        return 0;
    }

    print_metadata(tokens, num_tokens);

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].name);
        free(tokens[i].value);
    }

    return 0;
}