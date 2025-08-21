//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to hold the metadata
struct Metadata {
    char* name;
    char* value;
};

// Function to extract metadata from a file
void extract_metadata(const char* filename, struct Metadata* metadata) {
    // Open the file and check if it's valid
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    // Read the first line of the file
    char* line = NULL;
    size_t len = 0;
    ssize_t read = getline(&line, &len, file);
    if (read == -1) {
        printf("Error reading file: %s\n", filename);
        fclose(file);
        return;
    }

    // Parse the line to extract the metadata
    char* name = strtok(line, ":");
    char* value = strtok(NULL, ":");
    metadata->name = name;
    metadata->value = value;

    // Close the file
    fclose(file);
}

// Function to print the metadata
void print_metadata(struct Metadata* metadata) {
    printf("Name: %s\n", metadata->name);
    printf("Value: %s\n", metadata->value);
}

// Main function
int main(int argc, char** argv) {
    // Check the number of arguments
    if (argc != 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    // Extract the metadata
    struct Metadata metadata;
    extract_metadata(argv[1], &metadata);

    // Print the metadata
    print_metadata(&metadata);

    return 0;
}