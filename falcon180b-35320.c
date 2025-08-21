//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to extract metadata from a given file
void extract_metadata(FILE *file, char *filename) {
    char line[1024];
    bool found_metadata = false;

    // Read each line of the file
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Check if line contains metadata
        if (strstr(line, "author")!= NULL ||
            strstr(line, "title")!= NULL ||
            strstr(line, "date")!= NULL) {
            // Print filename and line number of metadata
            printf("%s:%d: %s\n", filename, ftell(file) - strlen(line) + 1, line);
            found_metadata = true;
        }
    }

    // If no metadata found, print message
    if (!found_metadata) {
        printf("%s: No metadata found.\n", filename);
    }
}

int main(int argc, char *argv[]) {
    // Check if correct number of arguments provided
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open file for reading
    FILE *file = fopen(argv[1], "r");

    // Check if file was opened successfully
    if (file == NULL) {
        printf("%s: Error opening file.\n", argv[1]);
        return 1;
    }

    // Extract metadata from file
    extract_metadata(file, argv[1]);

    // Close file
    fclose(file);

    return 0;
}