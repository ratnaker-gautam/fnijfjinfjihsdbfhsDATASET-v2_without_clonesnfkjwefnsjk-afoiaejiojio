//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a file
void extract_metadata(FILE *file, char *filename) {
    char line[MAX_LINE_LENGTH];
    char *metadata;
    int line_number = 0;

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;

        // Check for metadata in the line
        if (strstr(line, "author")!= NULL) {
            metadata = "Author: ";
        } else if (strstr(line, "title")!= NULL) {
            metadata = "Title: ";
        } else if (strstr(line, "date")!= NULL) {
            metadata = "Date: ";
        } else {
            continue;
        }

        // Extract the metadata value
        char *value = strstr(line, metadata);
        value += strlen(metadata);
        value[strcspn(value, "\n")] = '\0';

        // Print the metadata in a formatted way
        printf("%s %s\n", filename, value);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    char *filename = argv[1];
    extract_metadata(file, filename);

    fclose(file);
    return 0;
}