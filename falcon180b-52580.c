//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a C source file
void extract_metadata(FILE *file) {
    char line[MAX_LINE_LENGTH];
    char *filename = NULL;
    int linenumber = 0;
    int commentcount = 0;

    // Read the first line of the file to get the filename
    if (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        filename = strrchr(line, '/');
        if (filename == NULL) {
            filename = strrchr(line, '\\');
        }
        if (filename == NULL) {
            filename = line;
        } else {
            filename++;
        }
    }

    // Loop through the rest of the file to count comments and lines
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        linenumber++;
        if (line[0] == '/' && line[1] == '*') {
            commentcount++;
        } else if (line[0] == '*' && line[1] == '/') {
            commentcount--;
        }
    }

    // Print the extracted metadata
    printf("Filename: %s\n", filename);
    printf("Number of lines: %d\n", linenumber);
    printf("Number of comments: %d\n", commentcount);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    extract_metadata(file);

    fclose(file);
    return 0;
}