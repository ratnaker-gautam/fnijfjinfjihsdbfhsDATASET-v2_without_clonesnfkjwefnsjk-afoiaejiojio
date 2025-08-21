//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to extract metadata from a given file
void extract_metadata(char *filename) {
    FILE *file;
    char buffer[1024];
    int lines = 0;
    int words = 0;
    int characters = 0;

    // Open the file in read mode
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    // Loop through the file and extract metadata
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        lines++;
        characters += strlen(buffer);

        // Count the number of words in the line
        char *token = strtok(buffer, " ");
        while (token!= NULL) {
            words++;
            token = strtok(NULL, " ");
        }
    }

    // Print the metadata
    printf("File: %s\n", filename);
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);

    // Close the file
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    // Extract metadata from the given file
    extract_metadata(argv[1]);

    return 0;
}