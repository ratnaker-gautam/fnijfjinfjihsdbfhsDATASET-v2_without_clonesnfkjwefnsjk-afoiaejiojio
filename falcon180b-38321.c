//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char *key;
    char *value;
} metadata_t;

int parse_line(char *line, metadata_t *metadata) {
    char *delimiter = strchr(line, ':');
    if (delimiter == NULL) {
        return -1;
    }

    *delimiter = '\0';
    metadata->key = strdup(line);
    metadata->value = strdup(delimiter + 1);

    return 0;
}

void print_metadata(metadata_t *metadata) {
    printf("Key: %s\n", metadata->key);
    printf("Value: %s\n", metadata->value);
}

void free_metadata(metadata_t *metadata) {
    free(metadata->key);
    free(metadata->value);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata;

    file = fopen("metadata.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (parse_line(line, &metadata)!= 0) {
            fprintf(stderr, "Invalid metadata format.\n");
            continue;
        }

        print_metadata(&metadata);
        free_metadata(&metadata);
    }

    fclose(file);

    return 0;
}