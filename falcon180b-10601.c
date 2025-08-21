//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEY_SIZE 32
#define MAX_VALUE_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *input_file;
    metadata_t metadata;
    char line[MAX_LINE_SIZE];
    char *key, *value;
    int line_count = 0;

    // Open input file
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        exit(2);
    }

    // Initialize metadata
    memset(&metadata, 0, sizeof(metadata));

    // Read file line by line
    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        line_count++;

        // Extract key-value pair
        key = strtok(line, ":");
        value = strtok(NULL, ":");
        if (key == NULL || value == NULL) {
            printf("Error: Invalid metadata on line %d.\n", line_count);
            continue;
        }

        // Store key-value pair in metadata
        strncpy(metadata.key, key, MAX_KEY_SIZE);
        strncpy(metadata.value, value, MAX_VALUE_SIZE);

        // Print key-value pair
        printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
    }

    // Close input file
    fclose(input_file);

    return 0;
}