//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: peaceful
/*
 * C Metadata Extractor Example
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold the metadata information
struct Metadata {
    char title[256];
    char author[256];
    char description[1024];
};

// Function to extract the metadata from a file
void extract_metadata(struct Metadata *metadata, FILE *file) {
    // Initialize the metadata structure
    memset(metadata, 0, sizeof(struct Metadata));

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Check if the line contains the metadata
        if (strstr(line, "title") || strstr(line, "author") || strstr(line, "description")) {
            // Extract the metadata
            char *token = strtok(line, ":");
            if (token) {
                token = strtok(NULL, ":");
                if (token) {
                    // Save the metadata
                    if (strstr(line, "title")) {
                        strcpy(metadata->title, token);
                    } else if (strstr(line, "author")) {
                        strcpy(metadata->author, token);
                    } else if (strstr(line, "description")) {
                        strcpy(metadata->description, token);
                    }
                }
            }
        }
    }
}

int main() {
    // Open the file
    FILE *file = fopen("example.txt", "r");
    if (!file) {
        printf("Error opening file.\n");
        return 1;
    }

    // Create a metadata structure
    struct Metadata metadata;

    // Extract the metadata from the file
    extract_metadata(&metadata, file);

    // Print the metadata
    printf("Title: %s\n", metadata.title);
    printf("Author: %s\n", metadata.author);
    printf("Description: %s\n", metadata.description);

    // Close the file
    fclose(file);

    return 0;
}