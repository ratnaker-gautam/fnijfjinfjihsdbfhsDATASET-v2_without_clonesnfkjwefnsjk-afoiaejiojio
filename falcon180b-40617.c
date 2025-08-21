//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEY_SIZE 64
#define MAX_VALUE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} metadata_t;

int parse_line(char *line, metadata_t *metadata) {
    char *key_start = NULL, *value_start = NULL;
    int key_len = 0, value_len = 0;

    for (int i = 0; i < strlen(line); i++) {
        if (isspace(line[i])) {
            if (key_start == NULL) {
                key_start = line + i + 1;
            } else if (value_start == NULL) {
                value_start = line + i + 1;
            }
        } else if (key_start == NULL) {
            key_start = line + i;
        } else if (value_start == NULL) {
            value_start = line + i;
        }
    }

    if (key_start == NULL || value_start == NULL) {
        return 0;
    }

    key_len = strlen(key_start);
    value_len = strlen(value_start);

    if (key_len >= MAX_KEY_SIZE || value_len >= MAX_VALUE_SIZE) {
        return 0;
    }

    strcpy(metadata->key, key_start);
    strcpy(metadata->value, value_start);

    return 1;
}

int main(int argc, char **argv) {
    FILE *file = fopen(argv[1], "r");
    metadata_t metadata;

    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(metadata.key, MAX_KEY_SIZE, file)!= NULL) {
        parse_line(metadata.key, &metadata);
        if (metadata.key[0]!= '\0' && metadata.value[0]!= '\0') {
            printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
        }
        memset(&metadata, 0, sizeof(metadata_t));
    }

    fclose(file);

    return 0;
}