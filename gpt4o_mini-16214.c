//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to determine if a character is part of a word
int isWordCharacter(char c) {
    return isalpha(c) || c == '\''; // Include alphabetic characters and apostrophes
}

// Function to count words in a line
int countWordsInLine(const char *line) {
    int inWord = 0; // A flag to indicate whether we are currently in a word
    int wordCount = 0; // To count the number of words in the line

    // Loop through each character in the line
    while (*line) {
        if (isWordCharacter(*line)) {
            // If we're not currently in a word, we're now entering one
            if (!inWord) {
                inWord = 1;
                wordCount++;
            }
        } else {
            // If the character isn't part of a word, we leave the word
            inWord = 0;
        }
        line++;
    }
    
    return wordCount;
}

// Function to count words in a file
int countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        totalWords += countWordsInLine(line);
    }

    fclose(file);
    return totalWords;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];

    // Count words in the specified file
    int wordCount = countWordsInFile(filename);
    if (wordCount >= 0) {
        printf("Total number of words: %d\n", wordCount);
    } else {
        printf("An error occurred while counting words.\n");
    }

    return 0;
}