//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

int main() {
    FILE *input_file = NULL;
    char input_filename[MAX_LINE_LENGTH];
    char input_line[MAX_LINE_LENGTH];
    char *token = NULL;
    int line_number = 0;
    int word_count = 0;

    // Prompt user for input file name
    printf("Enter input file name: ");
    fgets(input_filename, MAX_LINE_LENGTH, stdin);

    // Remove trailing newline character
    input_filename[strcspn(input_filename, "\n")] = '\0';

    // Open input file
    input_file = fopen(input_filename, "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read input file line by line
    while (fgets(input_line, MAX_LINE_LENGTH, input_file)!= NULL) {
        line_number++;

        // Count words in line
        token = strtok(input_line, " ");
        while (token!= NULL) {
            word_count++;
            token = strtok(NULL, " ");
        }

        // Print line number and word count
        printf("Line %d: %d words\n", line_number, word_count);
        word_count = 0;
    }

    // Close input file
    fclose(input_file);

    return 0;
}