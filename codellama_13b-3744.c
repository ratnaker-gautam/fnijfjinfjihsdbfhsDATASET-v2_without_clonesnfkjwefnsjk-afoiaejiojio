//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: retro
// Retro C Metadata Extractor
#include <stdio.h>
#include <stdlib.h>

// Declare a struct to store the metadata
struct Metadata {
    char title[100];
    char author[100];
    char date[100];
    char description[100];
};

// Declare a function to extract the metadata from a file
void extractMetadata(char *filename, struct Metadata *metadata) {
    // Open the file
    FILE *file = fopen(filename, "r");

    // Check if the file is open
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return;
    }

    // Read the metadata from the file
    char buffer[100];
    fgets(buffer, sizeof(buffer), file);
    strcpy(metadata->title, buffer);
    fgets(buffer, sizeof(buffer), file);
    strcpy(metadata->author, buffer);
    fgets(buffer, sizeof(buffer), file);
    strcpy(metadata->date, buffer);
    fgets(buffer, sizeof(buffer), file);
    strcpy(metadata->description, buffer);

    // Close the file
    fclose(file);
}

// Test the function
int main() {
    // Declare a struct to store the metadata
    struct Metadata metadata;

    // Call the function to extract the metadata from a file
    extractMetadata("test.txt", &metadata);

    // Print the metadata
    printf("Title: %s\nAuthor: %s\nDate: %s\nDescription: %s\n", metadata.title, metadata.author, metadata.date, metadata.description);

    return 0;
}