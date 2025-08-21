//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 1024
#define MAX_LINE_LENGTH 1024

int main() {
    // Read input text from stdin
    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int num_lines = 0;
    while (fgets(lines[num_lines], MAX_LINE_LENGTH, stdin)) {
        num_lines++;
        if (num_lines >= MAX_LINES) {
            fprintf(stderr, "Error: Too many lines of input.\n");
            return EXIT_FAILURE;
        }
    }

    // Convert all text to lowercase
    for (int i = 0; i < num_lines; i++) {
        for (int j = 0; lines[i][j] != '\0'; j++) {
            lines[i][j] = tolower(lines[i][j]);
        }
    }

    // Count the number of occurrences of each word
    char words[MAX_LINES * MAX_LINE_LENGTH];
    int num_words = 0;
    for (int i = 0; i < num_lines; i++) {
        char *p = strtok(lines[i], " ");
        while (p != NULL) {
            strcpy(words[num_words], p);
            num_words++;
            p = strtok(NULL, " ");
        }
    }

    // Sort the words in alphabetical order
    qsort(words, num_words, sizeof(char *), strcmp);

    // Print the words and their counts
    int count = 0;
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i], words[i + 1]) == 0) {
            count++;
        } else {
            printf("%s: %d\n", words[i], count);
            count = 0;
        }
    }

    return EXIT_SUCCESS;
}