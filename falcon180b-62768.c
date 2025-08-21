//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Function to extract metadata from a file
void extract_metadata(FILE *file, char *filename) {
    char line[MAX_LINE_SIZE];
    char *metadata = NULL;
    size_t metadata_size = 0;

    // Read the file line by line
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        // Check if the line contains metadata
        if (strncmp(line, "Metadata:", 9) == 0) {
            // Extract the metadata from the line
            metadata = strstr(line, ": ") + 2;
            metadata_size = strlen(metadata);

            // Print the metadata
            printf("Metadata for %s:\n", filename);
            printf("%.*s\n", metadata_size, metadata);

            // Free the metadata memory
            free(metadata);
            metadata = NULL;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    // Extract metadata from the file
    extract_metadata(file, argv[1]);

    // Close the file
    fclose(file);

    return 0;
}