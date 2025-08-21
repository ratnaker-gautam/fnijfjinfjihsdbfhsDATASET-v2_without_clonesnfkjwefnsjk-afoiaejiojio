//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    Metadata metadata = {0};
    char line[MAX_LINE_LENGTH] = {0};

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* key = strtok(line, ": ");
        if (key == NULL) {
            continue;
        }

        char* value = strtok(NULL, ": ");
        if (value == NULL) {
            continue;
        }

        strncpy(metadata.key, key, MAX_KEY_LENGTH - 1);
        strncpy(metadata.value, value, MAX_VALUE_LENGTH - 1);
        metadata.key[MAX_KEY_LENGTH - 1] = '\0';
        metadata.value[MAX_VALUE_LENGTH - 1] = '\0';

        printf("Key: %s\nValue: %s\n\n", metadata.key, metadata.value);
    }

    fclose(file);
    return 0;
}