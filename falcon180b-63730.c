//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256

// Define the structure for metadata key-value pairs
typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

// Function to extract metadata from a file
void extract_metadata(FILE *file, Metadata *metadata) {
    char line[MAX_LINE_LENGTH];
    char *key, *value;

    // Read each line of the file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Check if the line contains a metadata key-value pair
        if ((key = strtok(line, ":"))!= NULL && (value = strtok(NULL, ":"))!= NULL) {
            // Extract the key and value from the line
            strncpy(metadata->key, key, MAX_KEY_LENGTH);
            strncpy(metadata->value, value, MAX_VALUE_LENGTH);
            metadata->key[MAX_KEY_LENGTH - 1] = '\0';
            metadata->value[MAX_VALUE_LENGTH - 1] = '\0';

            // Print the key-value pair to the console
            printf("Key: %s\nValue: %s\n\n", metadata->key, metadata->value);
        }
    }
}

int main() {
    // Open the input file
    FILE *input_file = fopen("input.txt", "r");

    // Check if the input file was opened successfully
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Initialize the metadata structure
    Metadata metadata;

    // Extract metadata from the input file
    extract_metadata(input_file, &metadata);

    // Close the input file
    fclose(input_file);

    return 0;
}