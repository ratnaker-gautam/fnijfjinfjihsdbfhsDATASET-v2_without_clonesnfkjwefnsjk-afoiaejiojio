//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

void add_metadata(metadata_t *metadata, const char *key, const char *value) {
    strcpy(metadata->key, key);
    strcpy(metadata->value, value);
}

int main() {
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    metadata_t metadata;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *key_start = strstr(line, "metadata:");
        if (key_start!= NULL) {
            char *key_end = strchr(key_start, '\n');
            if (key_end!= NULL) {
                *key_end = '\0';
                char *value_start = strstr(key_start, ":");
                if (value_start!= NULL) {
                    char *value_end = strchr(value_start, '\n');
                    if (value_end!= NULL) {
                        *value_end = '\0';
                        add_metadata(&metadata, key_start + strlen("metadata: "), value_start + strlen(": "));
                    }
                }
            }
        }
    }

    fclose(input_file);

    if (metadata.key[0] == '\0') {
        printf("No metadata found.\n");
    } else {
        printf("Key: %s\n", metadata.key);
        printf("Value: %s\n", metadata.value);
    }

    return 0;
}