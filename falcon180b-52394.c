//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

void parse_line(char *line, metadata_t *metadata) {
    char delimiter = '=';
    char *key_start = strchr(line, ':');
    if (key_start == NULL) {
        return;
    }
    *key_start = '\0';
    strncpy(metadata->key, line, MAX_KEY_LENGTH);
    metadata->key[MAX_KEY_LENGTH - 1] = '\0';
    key_start++;
    char *value_start = strchr(key_start, delimiter);
    if (value_start == NULL) {
        return;
    }
    *value_start = '\0';
    strncpy(metadata->value, key_start, MAX_VALUE_LENGTH);
    metadata->value[MAX_VALUE_LENGTH - 1] = '\0';
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }
    metadata_t metadata;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        parse_line(line, &metadata);
        if (metadata.key[0]!= '\0' && metadata.value[0]!= '\0') {
            printf("Key: %s, Value: %s\n", metadata.key, metadata.value);
        }
    }
    fclose(input_file);
    return 0;
}