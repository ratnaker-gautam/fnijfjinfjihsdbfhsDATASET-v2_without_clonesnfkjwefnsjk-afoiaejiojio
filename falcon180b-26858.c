//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

void metadata_init(metadata_t *metadata) {
    memset(metadata, 0, sizeof(metadata_t));
}

int metadata_parse_line(metadata_t *metadata, char *line) {
    char *key = line;
    char *value = strchr(line, ':');

    if (value == NULL) {
        return 0;
    }

    *value = '\0';
    value++;

    strncpy(metadata->key, key, MAX_KEY_LENGTH);
    strncpy(metadata->value, value, MAX_VALUE_LENGTH);

    return 1;
}

int metadata_parse_file(metadata_t *metadata, FILE *file) {
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (metadata_parse_line(metadata, line)) {
            return 1;
        }
    }

    return 0;
}

void metadata_print(metadata_t *metadata) {
    printf("Key: %s\nValue: %s\n", metadata->key, metadata->value);
}

int main(int argc, char *argv[]) {
    metadata_t metadata;
    metadata_init(&metadata);

    if (argc!= 2) {
        printf("Usage: %s <metadata_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    if (metadata_parse_file(&metadata, file)) {
        metadata_print(&metadata);
    } else {
        printf("No metadata found in file.\n");
    }

    fclose(file);

    return 0;
}