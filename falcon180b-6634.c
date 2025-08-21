//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to extract metadata from a file
void extract_metadata(FILE* file, char* filename) {
    char buffer[1024];
    int num_lines = 0;
    int num_words = 0;
    int num_chars = 0;
    int max_line_length = 0;

    // Read in the file line by line
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        num_lines++;

        // Count the number of words and characters in the line
        char* line = strtok(buffer, " \n\t\r");
        while (line!= NULL) {
            num_words++;
            int len = strlen(line);
            if (len > max_line_length) {
                max_line_length = len;
            }
            num_chars += len;
            line = strtok(NULL, " \n\t\r");
        }
    }

    // Print out the metadata
    printf("File name: %s\n", filename);
    printf("Number of lines: %d\n", num_lines);
    printf("Number of words: %d\n", num_words);
    printf("Number of characters: %d\n", num_chars);
    printf("Maximum line length: %d\n", max_line_length);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    // Extract metadata from the file
    extract_metadata(file, argv[1]);

    // Close the file
    fclose(file);

    return 0;
}