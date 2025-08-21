//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} metadata_t;

metadata_t *metadata_create() {
    metadata_t *metadata = malloc(sizeof(metadata_t));
    metadata->key = NULL;
    metadata->value = NULL;
    return metadata;
}

void metadata_destroy(metadata_t *metadata) {
    free(metadata->key);
    free(metadata->value);
    free(metadata);
}

void metadata_set_key(metadata_t *metadata, const char *key) {
    if (metadata->key) {
        free(metadata->key);
    }
    metadata->key = strdup(key);
}

void metadata_set_value(metadata_t *metadata, const char *value) {
    if (metadata->value) {
        free(metadata->value);
    }
    metadata->value = strdup(value);
}

int metadata_save_to_file(metadata_t *metadata, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        return -1;
    }
    fprintf(file, "# Metadata\n");
    fprintf(file, "%s=%s\n", metadata->key, metadata->value);
    fclose(file);
    return 0;
}

int metadata_load_from_file(metadata_t *metadata, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *key, *value;
        if (sscanf(line, "%31s=%1023s", key, value) == 2) {
            metadata_set_key(metadata, key);
            metadata_set_value(metadata, value);
        }
    }
    fclose(file);
    return 0;
}

int main() {
    metadata_t *metadata = metadata_create();
    metadata_set_key(metadata, "Author");
    metadata_set_value(metadata, "John Doe");
    metadata_save_to_file(metadata, "metadata.txt");
    metadata_destroy(metadata);
    metadata = metadata_create();
    metadata_load_from_file(metadata, "metadata.txt");
    printf("Author: %s\n", metadata->value);
    metadata_destroy(metadata);
    return 0;
}