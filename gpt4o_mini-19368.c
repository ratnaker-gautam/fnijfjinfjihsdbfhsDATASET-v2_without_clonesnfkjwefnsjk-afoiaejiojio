//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

// Function to count words in a given line
int countWordsInLine(const char *line) {
    int count = 0;
    char word[MAX_WORD_LENGTH];
    int index = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isspace(line[i]) || ispunct(line[i])) {
            if (index > 0) {
                // Add the word to count only if it is not empty
                count++;
                index = 0;
            }
        } else {
            word[index++] = line[i];
        }
    }

    // If the last word was being read and the line ended
    if (index > 0) {
        count++;
    }

    return count;
}

// Function to read a file and count total words
int countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        totalWords += countWordsInLine(line);
    }

    fclose(file);
    return totalWords;
}

// Function to display the results
void displayResults(const char *filename, int totalWords) {
    printf("Word Count Tool\n");
    printf("================\n");
    printf("File: %s\n", filename);
    printf("Total Words: %d\n\n", totalWords);
}

// Main function to drive the program
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int totalWords = countWordsInFile(filename);

    if (totalWords == -1) {
        return EXIT_FAILURE; // Error already reported in countWordsInFile
    }

    displayResults(filename, totalWords);
    return EXIT_SUCCESS;
}