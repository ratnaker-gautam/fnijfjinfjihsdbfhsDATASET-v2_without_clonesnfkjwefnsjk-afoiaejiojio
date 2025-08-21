//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: relaxed
/*
 * Word Count Tool
 *
 * This program takes a text file as input and counts the number of words,
 * characters, and lines in the file.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int words = 0, characters = 0, lines = 0;

    // Check for correct number of arguments
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    // Open the file
    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Count the number of words in the line
        words += count_words(line);

        // Count the number of characters in the line
        characters += strlen(line);

        // Count the number of lines
        lines++;
    }

    // Print the results
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
    printf("Lines: %d\n", lines);

    // Close the file
    fclose(file);

    return 0;
}

int count_words(char *line) {
    int words = 0;
    char *p = line;

    // Skip leading whitespace
    while (*p == ' ' || *p == '\t' || *p == '\n') {
        p++;
    }

    // Count the number of words
    while (*p != '\0') {
        if (*p == ' ' || *p == '\t' || *p == '\n') {
            words++;
            while (*p == ' ' || *p == '\t' || *p == '\n') {
                p++;
            }
        } else {
            p++;
        }
    }

    return words;
}