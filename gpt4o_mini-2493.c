//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void countWordsLinesChars(FILE *file, int *wordCount, int *lineCount, int *charCount) {
    char c;
    int inWord = 0;

    while ((c = fgetc(file)) != EOF) {
        (*charCount)++; // Count every character read
        
        if (c == '\n') {
            (*lineCount)++; // Increment line count for newline character
        }

        if (isspace(c)) {
            // If we encounter a space, we're potentially leaving a word
            if (inWord) {
                inWord = 0; // We are no longer in a word
                (*wordCount)++; // Increment word count
            }
        } else {
            inWord = 1; // We are in a word
        }
    }

    // If the last character sequence was a word, count it
    if (inWord) {
        (*wordCount)++;
    }
}

void displayCounts(int wordCount, int lineCount, int charCount) {
    printf("Word Count: %d\n", wordCount);
    printf("Line Count: %d\n", lineCount);
    printf("Character Count: %d\n", charCount);
}

int main() {
    char filepath[256];
    FILE *file;

    printf("Enter the path of the text file: ");
    fgets(filepath, sizeof(filepath), stdin);
    filepath[strcspn(filepath, "\n")] = 0; // Remove newline character from input

    // Open the file
    file = fopen(filepath, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    int wordCount = 0, lineCount = 0, charCount = 0;
    countWordsLinesChars(file, &wordCount, &lineCount, &charCount);
    
    // Close the file after counting
    fclose(file);

    // Display results to the user
    displayCounts(wordCount, lineCount, charCount);

    return EXIT_SUCCESS;
}