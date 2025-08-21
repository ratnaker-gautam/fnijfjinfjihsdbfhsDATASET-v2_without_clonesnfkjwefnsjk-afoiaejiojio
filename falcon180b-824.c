//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256

// Structure to hold metadata
typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

// Function to extract metadata from a line of text
void extractMetadata(char* line, Metadata* metadata) {
    char* key = strtok(line, ": ");
    char* value = strtok(NULL, ":");

    // Check if key and value were extracted successfully
    if (key == NULL || value == NULL) {
        return;
    }

    // Copy key and value to metadata structure
    strncpy(metadata->key, key, MAX_KEY_LENGTH);
    strncpy(metadata->value, value, MAX_VALUE_LENGTH);
}

// Function to print metadata
void printMetadata(Metadata* metadata) {
    printf("Key: %s\n", metadata->key);
    printf("Value: %s\n", metadata->value);
}

// Function to read metadata from a file
int readMetadataFromFile(FILE* file, Metadata* metadata) {
    char line[MAX_LINE_LENGTH];

    // Read file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Extract metadata from line
        extractMetadata(line, metadata);

        // Print metadata
        printMetadata(metadata);
    }

    return 0;
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE* inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    FILE* outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error: could not open output file.\n");
        fclose(inputFile);
        return 1;
    }

    Metadata metadata;

    // Read metadata from input file
    readMetadataFromFile(inputFile, &metadata);

    // Write metadata to output file
    fprintf(outputFile, "Key: %s\n", metadata.key);
    fprintf(outputFile, "Value: %s\n", metadata.value);

    // Close files
    fclose(inputFile);
    fclose(outputFile);

    return 0;
}