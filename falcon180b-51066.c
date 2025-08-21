//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: detailed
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

int metadata_count = 0;
Metadata metadata[100];

void extract_metadata(const char* line) {
    char* key = strtok(line, ":");
    char* value = strtok(NULL, ":");

    if (key == NULL || value == NULL) {
        return;
    }

    strncpy(metadata[metadata_count].key, key, MAX_KEY_LENGTH);
    strncpy(metadata[metadata_count].value, value, MAX_VALUE_LENGTH);

    metadata_count++;
}

void print_metadata() {
    printf("Metadata Count: %d\n", metadata_count);

    for (int i = 0; i < metadata_count; i++) {
        printf("Key: %s, Value: %s\n", metadata[i].key, metadata[i].value);
    }
}

int main() {
    FILE* file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        extract_metadata(line);
    }

    fclose(file);

    print_metadata();

    return 0;
}