//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: creative
// C Metadata Extractor Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store metadata
struct Metadata {
    char title[100];
    char author[100];
    char date[10];
    char tags[100];
};

// Function to extract metadata from a file
void extract_metadata(const char* file_name, struct Metadata* metadata) {
    // Open file for reading
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return;
    }

    // Read file line by line
    char line[1024];
    while (fgets(line, 1024, file)) {
        // Extract metadata from line
        if (strncmp(line, "title:", 6) == 0) {
            strcpy(metadata->title, line + 7);
        } else if (strncmp(line, "author:", 7) == 0) {
            strcpy(metadata->author, line + 8);
        } else if (strncmp(line, "date:", 5) == 0) {
            strcpy(metadata->date, line + 6);
        } else if (strncmp(line, "tags:", 5) == 0) {
            strcpy(metadata->tags, line + 6);
        }
    }

    // Close file
    fclose(file);
}

// Main function
int main(int argc, char* argv[]) {
    // Check arguments
    if (argc != 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    // Extract metadata from file
    struct Metadata metadata;
    extract_metadata(argv[1], &metadata);

    // Print metadata
    printf("Title: %s\n", metadata.title);
    printf("Author: %s\n", metadata.author);
    printf("Date: %s\n", metadata.date);
    printf("Tags: %s\n", metadata.tags);

    return 0;
}