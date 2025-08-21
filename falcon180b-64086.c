//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 1024

// Function to extract metadata from a file
void extract_metadata(FILE *file, char *metadata) {
    char line[MAX_METADATA_SIZE];
    char *key, *value;
    int in_metadata = 0;

    // Loop through each line in the file
    while (fgets(line, MAX_METADATA_SIZE, file)!= NULL) {
        // Check if we're currently in the metadata section
        if (in_metadata) {
            // Extract the key-value pair from the line
            key = strtok(line, ": ");
            value = strtok(NULL, ": ");

            // Append the key-value pair to the metadata string
            strcat(metadata, key);
            strcat(metadata, ": ");
            strcat(metadata, value);
            strcat(metadata, "\n");
        } else {
            // Check if we've reached the metadata section
            if (strcmp(line, "Metadata:") == 0) {
                in_metadata = 1;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Open the input and output files
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    // Extract metadata from the input file
    char metadata[MAX_METADATA_SIZE];
    extract_metadata(input_file, metadata);

    // Write the metadata to the output file
    fwrite(metadata, strlen(metadata), 1, output_file);

    // Close the input and output files
    fclose(input_file);
    fclose(output_file);

    printf("Metadata extracted successfully!\n");
    return 0;
}