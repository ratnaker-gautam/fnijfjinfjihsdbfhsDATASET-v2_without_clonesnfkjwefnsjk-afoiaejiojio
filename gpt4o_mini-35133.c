//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function prototype
void countWordsInFile(const char *filename);

// Main function
int main(int argc, char *argv[]) {
    // Check for command line arguments
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Count words in the specified file
    countWordsInFile(argv[1]);
    
    return 0;
}

// Function to count words, lines, and characters in the file
void countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    int ch;
    int wordCount = 0, lineCount = 0, characterCount = 0;
    int inWord = 0;

    while ((ch = fgetc(file)) != EOF) {
        characterCount++; // Increment character count

        if (ch == '\n') {
            lineCount++; // Increment line count
        }

        // Check if the character is a letter or digit
        if (isalnum(ch)) {
            if (!inWord) {
                inWord = 1; // We found the start of a new word
                wordCount++; // Increment word count
            }
        } else {
            inWord = 0; // We are no longer in a word
        }
    }

    // Check if file ended with a new line to count the last line
    if (characterCount > 0 && ch == '\n') {
        lineCount++;
    }

    // Close the file
    fclose(file);

    // Print the results
    printf("Results for file: %s\n", filename);
    printf("Total Words: %d\n", wordCount);
    printf("Total Lines: %d\n", lineCount);
    printf("Total Characters: %d\n", characterCount);
}