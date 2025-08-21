//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Struct to hold metadata information
typedef struct {
    char *filename;
    int file_size;
    char *file_type;
} Metadata;

// Function to extract metadata from a file
Metadata extract_metadata(char *filename) {
    FILE *fp;
    Metadata metadata;
    char line[MAX_LINE_SIZE];

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    // Extract filename
    fgets(line, MAX_LINE_SIZE, fp);
    metadata.filename = strdup(line);

    // Extract file size
    fgets(line, MAX_LINE_SIZE, fp);
    metadata.file_size = atoi(line);

    // Extract file type
    fgets(line, MAX_LINE_SIZE, fp);
    metadata.file_type = strdup(line);

    fclose(fp);
    return metadata;
}

// Function to print metadata
void print_metadata(Metadata metadata) {
    printf("Filename: %s\n", metadata.filename);
    printf("File size: %d bytes\n", metadata.file_size);
    printf("File type: %s\n", metadata.file_type);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    Metadata metadata = extract_metadata(argv[1]);
    print_metadata(metadata);

    free(metadata.filename);
    free(metadata.file_type);
    return 0;
}