//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Function to extract metadata from a file
void extract_metadata(char *filename) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *metadata = NULL;
    size_t len = 0;
    ssize_t read;

    // Open the file for reading
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    // Read the file line by line
    while ((read = getline(&line, &len, fp))!= -1) {
        // Check if the line contains metadata
        if (strstr(line, "Metadata: ")!= NULL) {
            // Extract the metadata from the line
            metadata = strstr(line, "Metadata: ") + strlen("Metadata: ");
            metadata[strcspn(metadata, "\n")] = '\0';
        }
    }

    // Print the extracted metadata
    if (metadata!= NULL) {
        printf("Metadata:\n%s\n", metadata);
    } else {
        printf("No metadata found\n");
    }

    // Close the file
    fclose(fp);
}

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments were provided
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Extract metadata from the file
    extract_metadata(argv[1]);

    return 0;
}