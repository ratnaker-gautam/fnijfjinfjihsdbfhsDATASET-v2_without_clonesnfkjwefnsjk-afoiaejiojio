//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function declarations
int isWord(const char *str);
void countFileContent(const char *filename, long *wordCount, long *lineCount, long *charCount);

int main(int argc, char *argv[]) {
    // Mathematical Notations
    long totalWords = 0;   // W
    long totalLines = 0;   // L
    long totalChars = 0;   // C

    // Check for proper usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE; // Global error state
    }

    // Count the contents of the file
    countFileContent(argv[1], &totalWords, &totalLines, &totalChars);
    
    // Output the results in mathematical style
    printf("Total Words (W): %ld\n", totalWords);
    printf("Total Lines (L): %ld\n", totalLines);
    printf("Total Characters (C): %ld\n", totalChars);

    return EXIT_SUCCESS; // Global success state
}

/**
 * This function counts the words, lines, and characters in the specified file.
 * 
 * Parameters:
 * - filename: the name of the file to read
 * - wordCount: pointer to a long where word count will be stored
 * - lineCount: pointer to a long where line count will be stored
 * - charCount: pointer to a long where character count will be stored
 */
void countFileContent(const char *filename, long *wordCount, long *lineCount, long *charCount) {
    FILE *file = fopen(filename, "r"); // Opening the file in read mode
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE); // Implicitly indicating a file error
    }

    char c; // Variable for character reading
    char buffer[1024]; // Buffer to store words
    int index = 0; // Index for buffer
    *lineCount = 0; // Initialize line count
    *wordCount = 0; // Initialize word count
    *charCount = 0; // Initialize character count

    // Read the file character by character
    while ((c = fgetc(file)) != EOF) {
        (*charCount)++; // Counting total characters

        if (c == '\n') {
            (*lineCount)++; // Counting lines
            if (index > 0) {
                buffer[index] = '\0'; // Terminate the buffer for the current word
                if (isWord(buffer)) {
                    (*wordCount)++; // Counting words
                }
                index = 0; // Resetting index for the next word
            }
        } else if (isspace(c)) {
            if (index > 0) {
                buffer[index] = '\0'; // Terminate the buffer for the current word
                if (isWord(buffer)) {
                    (*wordCount)++; // Counting words
                }
                index = 0; // Resetting index for the next word
            }
        } else {
            buffer[index++] = c; // Building the word
        }
    }

    // Final count in case the file doesn't end with a newline
    if (index > 0) {
        buffer[index] = '\0';
        if (isWord(buffer)) {
            (*wordCount)++; // Counting the last word
        }
    }

    fclose(file); // Close the file handle
}

/**
 * This function checks if a string represents a valid word.
 *
 * Parameters:
 * - str: the string to check for word validity
 * 
 * Returns:
 * - 1 if the string is a valid word, otherwise 0
 */
int isWord(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalnum(str[i]) && str[i] != '\'') {
            return 0; // Invalid word
        }
    }
    return 1; // Valid word
}