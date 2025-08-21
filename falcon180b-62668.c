//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 1024
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

void addMetadata(Metadata *metadata, char *key, char *value) {
    strcpy(metadata->key, key);
    strcpy(metadata->value, value);
}

void printMetadata(Metadata metadata) {
    printf("Key: %s\n", metadata.key);
    printf("Value: %s\n", metadata.value);
}

int main() {
    FILE *file = fopen("example.txt", "r");
    char line[MAX_LINE_LENGTH];
    Metadata metadata;

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *key_value_pair = strtok(line, ": ");
        if (key_value_pair == NULL) {
            continue;
        }

        char *key = strtok(key_value_pair, ":");
        char *value = strtok(NULL, ":");

        if (key == NULL || value == NULL) {
            continue;
        }

        addMetadata(&metadata, key, value);
    }

    fclose(file);

    printf("Metadata:\n");
    printMetadata(metadata);

    return 0;
}