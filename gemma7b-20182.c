//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1024

char **extract_metadata(char *source, int source_len) {
    char **tokens = NULL;
    int num_tokens = 0;
    char **metadata = NULL;
    int i = 0;

    // Tokenize the source text
    tokens = strtok(source, ":");

    // Count the number of tokens
    while (tokens[num_tokens] != NULL) {
        num_tokens++;
    }

    // Allocate memory for the metadata
    metadata = malloc(num_tokens * sizeof(char *));

    // Extract metadata from the tokens
    for (i = 0; i < num_tokens; i++) {
        char *key = strtok(tokens[i], ":");
        char *value = strtok(NULL, ":");

        metadata[i] = malloc((key ? strlen(key) + 1 : 0) + (value ? strlen(value) + 1 : 0));

        if (key) {
            strcpy(metadata[i], key);
        }

        if (value) {
            strcpy(metadata[i] + (key ? strlen(key) + 1 : 0), value);
        }
    }

    return metadata;
}

int main() {
    char *source = "foo:bar, baz:qux";
    char **metadata = extract_metadata(source, strlen(source));

    for (int i = 0; metadata[i] != NULL; i++) {
        printf("%s: %s\n", metadata[i][0], metadata[i][1]);
    }

    free(metadata);

    return 0;
}