//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_FILENAME_LENGTH 255
#define BUFFER_SIZE 1024

// Function prototypes
void countFileContent(const char *filename, long *wordCount, long *lineCount, long *charCount);
void usage(const char *programName);
int isWhitespace(char ch);

int main(int argc, char *argv[]) {
    long wordCount = 0, lineCount = 0, charCount = 0;

    // Check if the correct number of arguments is passed
    if (argc != 2) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Count words, lines, and characters in the specified file
    countFileContent(argv[1], &wordCount, &lineCount, &charCount);

    // Display the results
    printf("File: %s\n", argv[1]);
    printf("Words: %ld\n", wordCount);
    printf("Lines: %ld\n", lineCount);
    printf("Characters: %ld\n", charCount);

    return EXIT_SUCCESS;
}

// Function to count words, lines, and characters in a file
void countFileContent(const char *filename, long *wordCount, long *lineCount, long *charCount) {
    FILE *file;
    char buffer[BUFFER_SIZE];

    // Open the file for reading
    file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    // Read file content line by line
    while (fgets(buffer, BUFFER_SIZE, file)) {
        (*lineCount)++;  // Increment the line count
        *charCount += strlen(buffer);  // Increment the character count
        
        // Count words in the current line
        int inWord = 0;
        for (size_t i = 0; i < strlen(buffer); i++) {
            if (isWhitespace(buffer[i])) {
                if (inWord) {
                    (*wordCount)++;  // Increment word count if we've just exited a word
                    inWord = 0;  // Reset in-word flag
                }
            } else {
                inWord = 1;  // We're in a word
            }
        }
        if (inWord) {  // Check if the last segment is a word
            (*wordCount)++;
        }
    }

    // Close the file
    fclose(file);
}

// Function to display how to use the program
void usage(const char *programName) {
    fprintf(stderr, "Usage: %s <filename>\n", programName);
}

// Function to determine if a character is a whitespace
int isWhitespace(char ch) {
    return (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r');
}