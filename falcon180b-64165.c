//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LEN 256

// Function to extract metadata from a C program
void extract_metadata(char *filename) {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *token;
    int line_count = 0;
    int comment_count = 0;
    int function_count = 0;
    int variable_count = 0;

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    // Loop through each line
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        line_count++;

        // Check if line is a comment
        if (line[0] == '#' || line[0] == '/' && line[1] == '*') {
            comment_count++;
        }
        // Check if line is a function definition
        else if (strstr(line, "int main()")!= NULL) {
            function_count++;
        }
        // Check if line is a variable definition
        else if (strstr(line, "int ")!= NULL || strstr(line, "char ")!= NULL || strstr(line, "float ")!= NULL || strstr(line, "double ")!= NULL) {
            variable_count++;
        }
    }

    // Close the file
    fclose(fp);

    // Print the metadata
    printf("File: %s\n", filename);
    printf("Lines: %d\n", line_count);
    printf("Comments: %d\n", comment_count);
    printf("Functions: %d\n", function_count);
    printf("Variables: %d\n", variable_count);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    // Extract metadata from the C program
    extract_metadata(argv[1]);
    return 0;
}