//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Define the structure of the metadata to be extracted
typedef struct {
    char filename[MAX_LINE_SIZE];
    int filesize;
    char author[MAX_LINE_SIZE];
    char creationdate[MAX_LINE_SIZE];
    char modificationdate[MAX_LINE_SIZE];
} metadata;

// Function to extract metadata from a file
metadata extract_metadata(FILE *file) {
    metadata meta;
    char line[MAX_LINE_SIZE];

    // Read the first line for the filename
    fgets(line, MAX_LINE_SIZE, file);
    strcpy(meta.filename, line);

    // Skip the next line for the file size
    fgets(line, MAX_LINE_SIZE, file);

    // Read the next two lines for the author and creation date
    fgets(line, MAX_LINE_SIZE, file);
    strcpy(meta.author, line);
    fgets(line, MAX_LINE_SIZE, file);
    strcpy(meta.creationdate, line);

    // Read the next two lines for the modification date
    fgets(line, MAX_LINE_SIZE, file);
    strcpy(meta.modificationdate, line);

    // Get the file size from the second line
    meta.filesize = atoi(line);

    return meta;
}

// Function to print the metadata
void print_metadata(metadata meta) {
    printf("Filename: %s\n", meta.filename);
    printf("File size: %d bytes\n", meta.filesize);
    printf("Author: %s\n", meta.author);
    printf("Creation date: %s\n", meta.creationdate);
    printf("Modification date: %s\n", meta.modificationdate);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    metadata meta = extract_metadata(file);
    print_metadata(meta);

    fclose(file);
    return 0;
}