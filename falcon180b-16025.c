//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 1024

// Struct to hold metadata
typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

// Function to extract metadata
int extract_metadata(const char* filename, Metadata* metadata) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (line[0] == '#') {
            // Skip comment lines
            continue;
        }

        // Extract key-value pair
        char* key = strtok(line, ":");
        if (key == NULL) {
            printf("Error parsing line in file %s\n", filename);
            fclose(file);
            return 1;
        }

        char* value = strtok(NULL, ":");
        if (value == NULL) {
            printf("Error parsing line in file %s\n", filename);
            fclose(file);
            return 1;
        }

        // Copy key and value to struct
        strncpy(metadata->key, key, MAX_KEY_LENGTH);
        strncpy(metadata->value, value, MAX_VALUE_LENGTH);

        // Set null terminator for key and value
        metadata->key[MAX_KEY_LENGTH - 1] = '\0';
        metadata->value[MAX_VALUE_LENGTH - 1] = '\0';

        // Print extracted metadata
        printf("Key: %s\nValue: %s\n", metadata->key, metadata->value);
    }

    fclose(file);
    return 0;
}

int main() {
    Metadata metadata;
    extract_metadata("example.txt", &metadata);

    return 0;
}