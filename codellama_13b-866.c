//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: portable
/*
 * Text processing example program in a portable style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1024

int main(int argc, char *argv[]) {
    // Check if the input file is specified
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return 1;
    }

    // Open the input file
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Unable to open input file %s\n", argv[1]);
        return 1;
    }

    // Read the input file line by line
    char line[MAX_LINE_LENGTH];
    char *token;
    char *saveptr;
    int line_num = 0;
    while (fgets(line, MAX_LINE_LENGTH, input_file) != NULL) {
        // Split the line into tokens
        token = strtok_r(line, " ", &saveptr);
        while (token != NULL) {
            // Print the token
            printf("%s ", token);
            // Get the next token
            token = strtok_r(NULL, " ", &saveptr);
        }
        // Print a newline
        printf("\n");
        // Increment the line number
        line_num++;
    }

    // Close the input file
    fclose(input_file);

    return 0;
}