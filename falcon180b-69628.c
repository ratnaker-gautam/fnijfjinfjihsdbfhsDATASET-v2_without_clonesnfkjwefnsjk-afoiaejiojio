//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to extract metadata from a file
void extract_metadata(FILE *file) {
    char buffer[1024];
    char *metadata;

    // Read the first 1024 bytes of the file
    fread(buffer, sizeof(char), 1024, file);

    // Find the metadata in the buffer
    metadata = strstr(buffer, "metadata");

    // If metadata is found, print it
    if (metadata!= NULL) {
        printf("Metadata found:\n");
        metadata += strlen("metadata");
        while (*metadata!= '\n') {
            printf("%c", *metadata);
            metadata++;
        }
        printf("\n");
    } else {
        printf("Metadata not found.\n");
    }
}

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments are provided
    if (argc!= 3) {
        printf("Usage: %s <filename> <metadata_key>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Extract the metadata from the file
    extract_metadata(file);

    // Close the file
    fclose(file);

    return 0;
}