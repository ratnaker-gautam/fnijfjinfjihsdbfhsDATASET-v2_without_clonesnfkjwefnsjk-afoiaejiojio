//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_FILENAME_LENGTH 256
#define MAX_BUFFER_SIZE 1024

// Function Declarations
int isEndOfWord(char current, char previous);
void countWordsInFile(const char *filename);

// Main Function
int main(int argc, char *argv[]) {
    // Check if the filename is provided
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Call the function to count words in the specified file
    countWordsInFile(argv[1]);
    return 0;
}

// Function to determine if the current character signifies the end of a word
int isEndOfWord(char current, char previous) {
    // Define criteria for a word boundary
    if (isspace(current) && !isspace(previous)) {
        return 1; // End of a word detected
    }
    return 0; // No word boundary found
}

// Function to count words present in a file
void countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        return;
    }

    int wordCount = 0;
    char buffer[MAX_BUFFER_SIZE];
    char previousChar = ' '; // Start assuming we are at a space

    // Read characters from the file one line at a time
    while (fgets(buffer, sizeof(buffer), file)) {
        for (int i = 0; buffer[i] != '\0'; i++) {
            char currentChar = buffer[i];

            // Check if the current character marks the end of a word
            if (isEndOfWord(currentChar, previousChar)) {
                wordCount++;
            }

            // Update previous character to current character
            previousChar = currentChar;
        }
    }

    // Check for the last word in the buffer if it didn't end with a space
    if (!isspace(previousChar) && previousChar != '\0') {
        wordCount++;
    }

    // Output the result
    printf("Total number of words in %s: %d\n", filename, wordCount);

    // Close the file
    fclose(file);
}