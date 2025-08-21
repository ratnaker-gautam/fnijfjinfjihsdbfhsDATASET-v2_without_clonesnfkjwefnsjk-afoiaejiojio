//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the metadata
#define MAX_METADATA_SIZE 1024

// Define the metadata struct
typedef struct {
    char filename[MAX_METADATA_SIZE];
    int filesize;
    char date_created[MAX_METADATA_SIZE];
    char author[MAX_METADATA_SIZE];
} Metadata;

// Function to extract metadata from a file
void extract_metadata(FILE *file, Metadata *metadata) {
    // Initialize all fields to empty strings
    strcpy(metadata->filename, "");
    metadata->filesize = 0;
    strcpy(metadata->date_created, "");
    strcpy(metadata->author, "");

    // Read the filename
    fseek(file, 0, SEEK_SET);
    fread(metadata->filename, MAX_METADATA_SIZE, 1, file);
    metadata->filename[MAX_METADATA_SIZE - 1] = '\0';

    // Read the filesize
    fseek(file, 0, SEEK_SET);
    fread(&metadata->filesize, 4, 1, file);

    // Read the date created
    fseek(file, 0, SEEK_SET);
    fread(metadata->date_created, MAX_METADATA_SIZE, 1, file);
    metadata->date_created[MAX_METADATA_SIZE - 1] = '\0';

    // Read the author
    fseek(file, 0, SEEK_SET);
    fread(metadata->author, MAX_METADATA_SIZE, 1, file);
    metadata->author[MAX_METADATA_SIZE - 1] = '\0';
}

// Function to print metadata
void print_metadata(Metadata *metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Filesize: %d bytes\n", metadata->filesize);
    printf("Date created: %s\n", metadata->date_created);
    printf("Author: %s\n", metadata->author);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the correct number of arguments were provided
    if (argc!= 2) {
        printf("Usage:./metadata_extractor <filename>\n");
        return 1;
    }

    // Open the file
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    // Extract metadata from the file
    Metadata metadata;
    extract_metadata(file, &metadata);

    // Print metadata
    print_metadata(&metadata);

    // Close the file
    fclose(file);

    return 0;
}