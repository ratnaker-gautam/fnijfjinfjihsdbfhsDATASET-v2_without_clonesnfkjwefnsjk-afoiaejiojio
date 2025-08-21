//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

void metadata_init(metadata_t *meta) {
    memset(meta, 0, sizeof(metadata_t));
}

int metadata_add_key_value(metadata_t *meta, char *key, char *value) {
    if (meta->key[0]!= '\0') {
        return -1;
    }

    strncpy(meta->key, key, MAX_KEY_LENGTH - 1);
    strncpy(meta->value, value, MAX_VALUE_LENGTH - 1);

    return 0;
}

int metadata_extract(FILE *file, metadata_t *meta) {
    char line[MAX_LINE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    char *delimiter = "=";
    char *token;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, delimiter);
        if (token!= NULL) {
            strncpy(key, token, MAX_KEY_LENGTH - 1);
        } else {
            continue;
        }

        token = strtok(NULL, delimiter);
        if (token!= NULL) {
            strncpy(value, token, MAX_VALUE_LENGTH - 1);
        } else {
            continue;
        }

        if (metadata_add_key_value(meta, key, value) == 0) {
            printf("Key: %s, Value: %s\n", key, value);
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    metadata_t meta;
    metadata_init(&meta);

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return -1;
    }

    metadata_extract(file, &meta);

    fclose(file);

    return 0;
}