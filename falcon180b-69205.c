//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surrealist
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
    FILE *file;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata;
    int found_metadata = 0;

    // Open input file
    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file.\n");
        return 1;
    }

    // Read each line of the input file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Check if the line contains metadata
        if (strstr(line, "metadata:")!= NULL) {
            // Extract key-value pairs from the metadata
            char *key = strtok(line, ": ");
            char *value = strtok(NULL, ": ");

            // Store the key-value pairs in the metadata struct
            strncpy(metadata.key, key, MAX_KEY_LENGTH);
            strncpy(metadata.value, value, MAX_VALUE_LENGTH);

            // Set the flag to indicate that metadata has been found
            found_metadata = 1;
        }
    }

    // Close the input file
    fclose(file);

    // Print the extracted metadata
    if (found_metadata) {
        printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
    } else {
        printf("No metadata found.\n");
    }

    return 0;
}