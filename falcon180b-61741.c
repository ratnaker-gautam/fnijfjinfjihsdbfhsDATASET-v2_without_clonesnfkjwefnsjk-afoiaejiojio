//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Function to extract metadata from a file
void extract_metadata(FILE *file_ptr, char *filename) {
    char line[MAX_LINE_SIZE];
    char *key, *value;
    int found_metadata = 0;

    // Loop through each line in the file
    while (fgets(line, MAX_LINE_SIZE, file_ptr)!= NULL) {
        // Check if the line contains metadata
        if (strstr(line, "metadata")!= NULL) {
            found_metadata = 1;

            // Extract key-value pairs from the metadata
            while (fgets(line, MAX_LINE_SIZE, file_ptr)!= NULL) {
                if (strstr(line, "=")!= NULL) {
                    // Split the line into key-value pair
                    key = strtok(line, "=");
                    value = strtok(NULL, "=");

                    // Print the key-value pair
                    printf("%s: %s\n", key, value);
                }
            }
            break;
        }
    }

    if (!found_metadata) {
        printf("No metadata found in %s\n", filename);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <filename> <metadata_key>\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE *file_ptr = fopen(argv[1], "r");

    if (file_ptr == NULL) {
        printf("Error opening %s\n", argv[1]);
        return 1;
    }

    // Extract metadata from the file
    extract_metadata(file_ptr, argv[1]);

    // Close the file
    fclose(file_ptr);

    return 0;
}