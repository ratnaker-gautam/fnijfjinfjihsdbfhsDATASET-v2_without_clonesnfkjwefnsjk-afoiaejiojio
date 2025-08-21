//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a file
void extract_metadata(FILE *file, char *filename) {
    char line[MAX_LINE_LENGTH];
    char *author = NULL;
    char *title = NULL;
    char *date = NULL;
    char *time = NULL;

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Check if the line contains metadata
        if (strstr(line, "author:")!= NULL) {
            author = strtok(line, " ");
        } else if (strstr(line, "title:")!= NULL) {
            title = strtok(line, " ");
        } else if (strstr(line, "date:")!= NULL) {
            date = strtok(line, " ");
        } else if (strstr(line, "time:")!= NULL) {
            time = strtok(line, " ");
        }
    }

    // Print the extracted metadata
    printf("Metadata for file '%s':\n", filename);
    if (author!= NULL) {
        printf("  Author: %s\n", author);
    }
    if (title!= NULL) {
        printf("  Title: %s\n", title);
    }
    if (date!= NULL) {
        printf("  Date: %s\n", date);
    }
    if (time!= NULL) {
        printf("  Time: %s\n", time);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char *filename = argv[1];
    extract_metadata(file, filename);

    fclose(file);
    return 0;
}