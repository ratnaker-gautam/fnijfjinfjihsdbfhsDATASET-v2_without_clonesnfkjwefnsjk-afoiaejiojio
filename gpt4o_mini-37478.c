//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Function declarations
void countTextAttributes(FILE *file, long *wordCount, long *lineCount, long *charCount);
void displayCounts(long wordCount, long lineCount, long charCount);
int isDelimiter(char c);

int main(int argc, char *argv[]) {
    // Check number of arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    // Check if file opened successfully
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    long wordCount = 0, lineCount = 0, charCount = 0;
    
    // Count words, lines, and characters in the file
    countTextAttributes(file, &wordCount, &lineCount, &charCount);

    // Close the file
    fclose(file);
    
    // Display the counts
    displayCounts(wordCount, lineCount, charCount);

    return EXIT_SUCCESS;
}

// Function to count words, lines, and characters
void countTextAttributes(FILE *file, long *wordCount, long *lineCount, long *charCount) {
    char c;
    int inWord = 0; // Indicator for whether we are currently within a word

    while ((c = fgetc(file)) != EOF) {
        (*charCount)++; // Increment character count
        
        // Check for new line character
        if (c == '\n') {
            (*lineCount)++;
        }

        // Check for word boundaries using a delimiter function
        if (isDelimiter(c)) {
            if (inWord) {
                inWord = 0; // End of a word
            }
        } else {
            if (!inWord) {
                inWord = 1; // Start of a new word
                (*wordCount)++; // Increment word count
            }
        }
    }

    // If the last character is not a newline, we need to handle the last line
    if (*charCount > 0 && c != '\n') {
        (*lineCount)++;
    }
}

// Helper function to check for delimiters (whitespace and punctuation)
int isDelimiter(char c) {
    return isspace(c) || ispunct(c);
}

// Function to display the results
void displayCounts(long wordCount, long lineCount, long charCount) {
    printf("Word Count: %ld\n", wordCount);
    printf("Line Count: %ld\n", lineCount);
    printf("Character Count: %ld\n", charCount);
}