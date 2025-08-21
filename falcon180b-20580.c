//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

bool is_metadata_key(const char *line) {
    return strncmp(line, "metadata_key", strlen("metadata_key")) == 0;
}

bool is_metadata_value(const char *line) {
    return strncmp(line, "metadata_value", strlen("metadata_value")) == 0;
}

void parse_metadata_key(const char *key_value, metadata_t *metadata) {
    char *key;
    char *value;
    char delimiter = '=';

    key = strtok(key_value, &delimiter);
    value = strtok(NULL, &delimiter);

    strncpy(metadata->key, key, MAX_KEY_LENGTH);
    strncpy(metadata->value, value, MAX_VALUE_LENGTH);
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata;
    bool in_metadata_section = false;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        if (is_metadata_key(line)) {
            in_metadata_section = true;
        } else if (is_metadata_value(line)) {
            if (in_metadata_section) {
                parse_metadata_key(line, &metadata);
            }
        } else if (in_metadata_section) {
            in_metadata_section = false;
        }
    }

    fclose(input_file);

    printf("Metadata:\n");
    printf("Key: %s\n", metadata.key);
    printf("Value: %s\n", metadata.value);

    return 0;
}