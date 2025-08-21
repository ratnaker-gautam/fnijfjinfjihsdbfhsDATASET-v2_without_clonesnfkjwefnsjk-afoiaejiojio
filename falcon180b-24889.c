//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024

// Function to split a string into tokens
char *tokenize(char *str) {
    char *token = strtok(str, " \t\n\r\f\v");
    while (token!= NULL) {
        printf("%s ", token);
        token = strtok(NULL, " \t\n\r\f\v");
    }
    printf("\n");
}

// Function to parse a resume
void parseResume(char *filename) {
    FILE *fp;
    char line[MAX_LINE];

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE, fp)!= NULL) {
        // Tokenize each line
        tokenize(line);
    }

    // Close the file
    fclose(fp);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Parse the resume
    parseResume(argv[1]);

    return 0;
}