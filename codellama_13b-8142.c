//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: statistical
// C Metadata Extractor Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for storing metadata information
typedef struct {
    char* name;
    char* value;
} Metadata;

// Function for extracting metadata from a file
void extractMetadata(char* filePath, Metadata* metadata) {
    // Open the file
    FILE* file = fopen(filePath, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }

    // Read the first line of the file
    char line[1024];
    fgets(line, 1024, file);

    // Extract the metadata information from the first line
    char* name = strtok(line, "=");
    char* value = strtok(NULL, "=");

    // Store the metadata in the struct
    metadata->name = name;
    metadata->value = value;

    // Close the file
    fclose(file);
}

// Function for printing the metadata
void printMetadata(Metadata* metadata) {
    printf("Metadata:\n");
    printf("  Name: %s\n", metadata->name);
    printf("  Value: %s\n", metadata->value);
}

int main() {
    // Initialize the metadata struct
    Metadata metadata;

    // Extract the metadata from the file
    extractMetadata("example.txt", &metadata);

    // Print the metadata
    printMetadata(&metadata);

    return 0;
}