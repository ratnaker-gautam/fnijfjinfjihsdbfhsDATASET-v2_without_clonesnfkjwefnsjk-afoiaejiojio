//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

typedef struct {
    char *key;
    char *value;
} metadata_t;

metadata_t *metadata_parse(char *metadata) {
    char *key = NULL, *value = NULL;
    metadata_t *result = NULL;
    int num_metadata = 0;
    char *line = strtok(metadata, "\n");

    while (line!= NULL) {
        char *token = strtok(line, ":");
        if (token == NULL) {
            printf("Invalid metadata format\n");
            exit(1);
        }
        key = token;
        token = strtok(NULL, ":");
        if (token == NULL) {
            printf("Invalid metadata format\n");
            exit(1);
        }
        value = token;
        result = realloc(result, sizeof(metadata_t) * ++num_metadata);
        result[num_metadata - 1].key = strdup(key);
        result[num_metadata - 1].value = strdup(value);
        line = strtok(NULL, "\n");
    }

    return result;
}

void metadata_print(metadata_t *metadata, int num_metadata) {
    for (int i = 0; i < num_metadata; i++) {
        printf("%s: %s\n", metadata[i].key, metadata[i].value);
    }
}

int main() {
    char *metadata = "Author: John Doe\nTitle: The Adventures of Alice\nGenre: Fiction";
    metadata_t *result = metadata_parse(metadata);
    metadata_print(result, 3);
    for (int i = 0; i < 3; i++) {
        free(result[i].key);
        free(result[i].value);
    }
    free(result);
    return 0;
}