//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
void initializeCounts(int *lines, int *words, int *characters);
void processFile(const char *filename, int *lines, int *words, int *characters);
void displayCounts(int lines, int words, int characters);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int lines, words, characters;
    initializeCounts(&lines, &words, &characters);
    
    processFile(argv[1], &lines, &words, &characters);
    displayCounts(lines, words, characters);

    return EXIT_SUCCESS;
}

// Initialize counts
void initializeCounts(int *lines, int *words, int *characters) {
    *lines = 0;
    *words = 0;
    *characters = 0;
}

// Process the file to count lines, words, and characters
void processFile(const char *filename, int *lines, int *words, int *characters) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        (*lines)++; // Count the line
        (*characters) += strlen(line); // Count the characters

        int inWord = 0; // Flag to track if we are in a word
        for (int i = 0; line[i] != '\0'; i++) {
            if (isspace(line[i])) {
                inWord = 0; // We are not in a word anymore
            } else {
                if (inWord == 0) {
                    (*words)++; // We've found a new word
                    inWord = 1; // Set flag as we've entered a word
                }
            }
        }
    }
    
    fclose(file);
}

// Display the counts of lines, words, and characters
void displayCounts(int lines, int words, int characters) {
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
}