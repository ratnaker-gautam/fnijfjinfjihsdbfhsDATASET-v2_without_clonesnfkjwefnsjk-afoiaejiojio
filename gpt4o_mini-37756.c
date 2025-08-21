//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void countWords(FILE *file, int *wordCount, int *inWord) {
    char c;
    if ((c = fgetc(file)) != EOF) {
        // Check if the character is whitespace
        if (isspace(c)) {
            // If we are in a word, we mark it as finished
            if (*inWord) {
                (*wordCount)++;
                *inWord = 0; // Mark as we are not in a word now
            }
        } else {
            // We are currently in a word
            *inWord = 1;
        }
        // Recursive call processing the next character
        countWords(file, wordCount, inWord);
    } else {
        // End of file
        if (*inWord) {
            // If we were in a word, we count it at the end of the file
            (*wordCount)++;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1; // Exit if the arguments are not as expected
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return 1; // Exit on failure to open the file
    }

    int wordCount = 0;  // To store total word count
    int inWord = 0;     // To track if we are within a word

    countWords(file, &wordCount, &inWord); // Start the word counting

    fclose(file); // Close the file

    printf("Total words: %d\n", wordCount); // Output the total words counted

    return 0; // Success
}