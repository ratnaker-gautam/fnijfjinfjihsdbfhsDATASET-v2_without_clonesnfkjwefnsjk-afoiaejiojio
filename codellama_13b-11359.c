//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: creative
/*
 * C Word Count Tool
 *
 * This program takes a text file as input and counts the number of words, lines, and characters.
 * It uses a combination of string functions and file I/O to perform the counting.
 */

#include <stdio.h>
#include <string.h>

int main() {
    // Declare variables for file input/output and string manipulation
    FILE *file;
    char line[100];
    char *token;
    int word_count = 0, line_count = 0, char_count = 0;

    // Open the file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read each line of the file and tokenize it
    while (fgets(line, 100, file) != NULL) {
        // Count the number of words
        token = strtok(line, " ");
        while (token != NULL) {
            word_count++;
            token = strtok(NULL, " ");
        }

        // Count the number of lines
        line_count++;

        // Count the number of characters
        char_count += strlen(line);
    }

    // Print the results
    printf("Word Count: %d\n", word_count);
    printf("Line Count: %d\n", line_count);
    printf("Character Count: %d\n", char_count);

    // Close the file
    fclose(file);

    return 0;
}