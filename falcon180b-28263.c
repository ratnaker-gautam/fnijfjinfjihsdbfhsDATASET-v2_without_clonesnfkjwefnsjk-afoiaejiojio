//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: light-weight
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

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    metadata_t metadata;
    strcpy(metadata.key, "");
    strcpy(metadata.value, "");

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        if (strstr(line, ": ")) {
            char *key = line;
            char *value = strchr(line, ':') + 2;

            if (strlen(key) > MAX_KEY_LENGTH - 1) {
                printf("Error: Key is too long\n");
                fclose(file);
                return 1;
            }

            if (strlen(value) > MAX_VALUE_LENGTH - 1) {
                printf("Error: Value is too long\n");
                fclose(file);
                return 1;
            }

            strcpy(metadata.key, key);
            strcpy(metadata.value, value);
        }
    }

    fclose(file);

    printf("Filename: %s\n", argv[1]);
    printf("Metadata:\n");
    printf("Key: %s\n", metadata.key);
    printf("Value: %s\n", metadata.value);

    return 0;
}