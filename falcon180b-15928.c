//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} metadata_t;

void metadata_free(metadata_t *metadata) {
    free(metadata->key);
    free(metadata->value);
    free(metadata);
}

size_t metadata_count = 0;
metadata_t *metadata_array = NULL;

void metadata_add(char *key, char *value) {
    metadata_t *new_metadata = (metadata_t *)malloc(sizeof(metadata_t));
    new_metadata->key = strdup(key);
    new_metadata->value = strdup(value);
    metadata_array = (metadata_t *)realloc(metadata_array, sizeof(metadata_t) * ++metadata_count);
    metadata_array[metadata_count - 1] = *new_metadata;
    metadata_free(new_metadata);
}

void metadata_print() {
    for (size_t i = 0; i < metadata_count; ++i) {
        printf("%s: %s\n", metadata_array[i].key, metadata_array[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *key = NULL;
    char *value = NULL;
    size_t key_length = 0;
    size_t value_length = 0;

    FILE *file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncmp(line, "Key:", 4) == 0) {
            key = line + 5;
            key_length = strlen(key);
        } else if (strncmp(line, "Value:", 6) == 0) {
            value = line + 7;
            value_length = strlen(value);
        } else if (key!= NULL && value!= NULL) {
            metadata_add(key, value);
            key = NULL;
            value = NULL;
        }
    }

    if (key!= NULL || value!= NULL) {
        printf("Error: invalid metadata format.\n");
        return 1;
    }

    fclose(file);

    metadata_print();

    return 0;
}