//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a C file
void extract_metadata(FILE *file, char *filename) {
    char line[MAX_LINE_LENGTH];
    char *metadata_key = NULL;
    char *metadata_value = NULL;

    // Read each line of the file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Check if the line starts with '#define '
        if (strncmp(line, "#define ", 8) == 0) {
            // Extract the metadata key and value from the line
            metadata_key = strtok(line + 8, " \t\r\n");
            metadata_value = strtok(NULL, " \t\r\n");

            // Print the metadata key and value
            printf("Metadata for file '%s':\n", filename);
            printf("Key: %s\nValue: %s\n", metadata_key, metadata_value);

            // Free the memory allocated for the metadata key and value
            free(metadata_key);
            free(metadata_value);

            // Exit the loop since we've found the metadata
            break;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: unable to open file '%s'\n", argv[1]);
        return 1;
    }

    // Extract the metadata from the file
    extract_metadata(file, argv[1]);

    // Close the file
    fclose(file);

    return 0;
}