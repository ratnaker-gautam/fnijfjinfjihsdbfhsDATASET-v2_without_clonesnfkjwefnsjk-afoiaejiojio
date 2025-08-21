//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 64

typedef struct {
    char *name;
    char *value;
} metadata_t;

metadata_t *metadata_extract(char *input) {
    char *line = strtok(input, "\n");
    int num_tokens = 0;
    metadata_t *metadata = malloc(sizeof(metadata_t) * MAX_TOKENS);

    while (line!= NULL) {
        char *token = strtok(line, ":");
        char *value = strtok(NULL, ":");

        if (token!= NULL && value!= NULL) {
            metadata[num_tokens].name = strdup(token);
            metadata[num_tokens].value = strdup(value);
            num_tokens++;
        }

        line = strtok(NULL, "\n");
    }

    metadata[num_tokens].name = NULL;
    metadata[num_tokens].value = NULL;

    return metadata;
}

void metadata_print(metadata_t *metadata) {
    for (int i = 0; metadata[i].name!= NULL; i++) {
        printf("%s: %s\n", metadata[i].name, metadata[i].value);
    }
}

int main() {
    char *input = "Author: John Doe\nTitle: The Catcher in the Rye\nYear: 1951";
    metadata_t *metadata = metadata_extract(input);
    metadata_print(metadata);

    return 0;
}