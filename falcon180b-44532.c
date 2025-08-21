//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to extract metadata from a C program
void extract_metadata(char *filename) {
    FILE *fp;
    char line[1024];
    int count = 0;

    // Open the file for reading
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    // Extract the number of lines in the file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        count++;
    }

    // Extract the number of functions in the file
    rewind(fp);
    int functions = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "{")!= NULL) {
            functions++;
        }
    }

    // Extract the number of comments in the file
    rewind(fp);
    int comments = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "//")!= NULL || strstr(line, "/*")!= NULL) {
            comments++;
        }
    }

    // Print the metadata
    printf("Number of lines: %d\n", count);
    printf("Number of functions: %d\n", functions);
    printf("Number of comments: %d\n", comments);

    // Close the file
    fclose(fp);
}

// Main function
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Extract metadata from the input file
    extract_metadata(argv[1]);

    return 0;
}