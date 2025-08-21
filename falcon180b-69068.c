//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Define the maximum length of a metadata key or value
#define MAX_METADATA_LENGTH 1024

// Define the structure for a single metadata entry
typedef struct {
    char key[MAX_METADATA_LENGTH];
    char value[MAX_METADATA_LENGTH];
} MetadataEntry;

// Function to extract metadata from a file
void extractMetadata(const char *filename, MetadataEntry *metadata) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    // Initialize all metadata entries to empty strings
    memset(metadata, 0, sizeof(MetadataEntry));

    // Loop through each line in the file
    char line[MAX_METADATA_LENGTH];
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Trim leading/trailing whitespace from the line
        line[strcspn(line, "\r\n")] = '\0';

        // Check if the line contains a metadata key-value pair
        char *equalSign = strchr(line, '=');
        if (equalSign!= NULL) {
            *equalSign = '\0'; // Replace the equal sign with a null terminator
            strcpy(metadata->key, line);
            strcpy(metadata->value, equalSign + 1);
        }
    }

    fclose(file);
}

// Function to print the extracted metadata
void printMetadata(MetadataEntry *metadata) {
    printf("File Metadata:\n");
    for (int i = 0; i < sizeof(MetadataEntry) / sizeof(char*); i++) {
        if (metadata->key[i]!= '\0' && metadata->value[i]!= '\0') {
            printf("%s: %s\n", metadata->key[i], metadata->value[i]);
        }
    }
}

// Main function to run the program
int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    MetadataEntry metadata;
    extractMetadata(argv[1], &metadata);
    printMetadata(&metadata);

    return 0;
}