//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to extract metadata from a given file
void extract_metadata(FILE *file) {
    // Initialize variables
    char line[1024];
    char *metadata = NULL;
    size_t metadata_size = 0;
    int metadata_found = 0;

    // Loop through each line in the file
    while ((fgets(line, sizeof(line), file))!= NULL) {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = '\0';

        // Check if line contains metadata
        if (strstr(line, "metadata")!= NULL) {
            // Extract metadata from line
            metadata = strstr(line, "metadata") + strlen("metadata");
            metadata_size = strlen(metadata);

            // Print metadata
            printf("Metadata found:\n%s\n", metadata);

            // Set metadata found flag
            metadata_found = 1;
        }
    }

    // Free metadata buffer
    free(metadata);

    // Check if metadata was found
    if (!metadata_found) {
        printf("No metadata found.\n");
    }
}

int main(int argc, char *argv[]) {
    // Check if file name was provided
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open file for reading
    FILE *file = fopen(argv[1], "r");

    // Check if file was opened successfully
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Extract metadata from file
    extract_metadata(file);

    // Close file
    fclose(file);

    return 0;
}