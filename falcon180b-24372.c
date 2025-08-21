//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Recursive function to extract metadata from a C file
void extract_metadata(FILE *fp, char *filename) {
    // Initialize variables
    char line[2048];
    char *token = NULL;
    char *key = NULL;
    char *value = NULL;
    int in_comment = 0;

    // Loop through each line of the file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        // Check if we are inside a comment
        if (line[0] == '/' && line[1] == '*') {
            in_comment = 1;
        } else if (line[0] == '*' && line[1] == '/') {
            in_comment = 0;
        }

        // Skip comments and empty lines
        if (in_comment || line[0] == '\n') {
            continue;
        }

        // Extract metadata key-value pairs
        token = strtok(line, " \t\r\n\"");
        while (token!= NULL) {
            if (key == NULL) {
                key = token;
            } else if (value == NULL) {
                value = token;
            } else {
                printf("%s = %s\n", key, value);
                key = NULL;
                value = NULL;
            }
            token = strtok(NULL, " \t\r\n\"");
        }
    }

    // Print any remaining key-value pairs
    if (key!= NULL && value!= NULL) {
        printf("%s = %s\n", key, value);
    }
}

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments were provided
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the input file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    // Extract metadata from the file
    extract_metadata(fp, argv[1]);

    // Close the input file
    fclose(fp);

    return 0;
}