//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} metadata_t;

int compare_metadata(const void *a, const void *b) {
    metadata_t *ma = (metadata_t *)a;
    metadata_t *mb = (metadata_t *)b;

    return strcmp(ma->key, mb->key);
}

int main() {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    metadata_t *metadata = NULL;
    int num_metadata = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *key_start = strstr(line, "key:");
        if (key_start!= NULL) {
            key_start += strlen("key:");
            char *value_start = strstr(key_start, "value:");
            if (value_start!= NULL) {
                value_start += strlen("value:");
                metadata_t *new_metadata = malloc(sizeof(metadata_t));
                new_metadata->key = strndup(key_start, value_start - key_start);
                new_metadata->value = strndup(value_start, strlen(value_start) - strlen("value:"));
                metadata = realloc(metadata, sizeof(metadata_t) * ++num_metadata);
                metadata[num_metadata - 1] = *new_metadata;
                free(new_metadata);
            }
        }
    }

    fclose(input_file);

    qsort(metadata, num_metadata, sizeof(metadata_t), compare_metadata);

    for (int i = 0; i < num_metadata; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }

    free(metadata);

    return 0;
}