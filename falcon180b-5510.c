//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEY_SIZE 64
#define MAX_VALUE_SIZE 256

// Struct to hold key-value pairs
typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValuePair;

// Function to extract metadata from a file
void extractMetadata(FILE *file, KeyValuePair *metadata) {
    char line[MAX_LINE_SIZE];
    char *key, *value;

    // Read each line of the file
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        // Check for metadata format: KEY=VALUE
        if ((key = strchr(line, '='))!= NULL) {
            *key = '\0';
            value = key + 1;

            // Remove leading/trailing whitespace from key and value
            while (isspace(*key)) key++;
            while (isspace(*value)) value++;

            // Copy key and value into struct
            strncpy(metadata->key, key, MAX_KEY_SIZE);
            strncpy(metadata->value, value, MAX_VALUE_SIZE);

            // Add metadata to array
            metadata++;
        }
    }
}

// Function to print metadata
void printMetadata(KeyValuePair *metadata) {
    printf("Metadata:\n");
    while (metadata!= NULL) {
        printf("%s: %s\n", metadata->key, metadata->value);
        metadata++;
    }
}

// Main function
int main(int argc, char *argv[]) {
    FILE *file;
    KeyValuePair metadata[MAX_KEY_SIZE]; // Assume maximum of 64 key-value pairs

    // Check for correct number of arguments
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }

    // Extract metadata from file
    extractMetadata(file, metadata);

    // Print extracted metadata
    printMetadata(metadata);

    // Close file
    fclose(file);

    return 0;
}