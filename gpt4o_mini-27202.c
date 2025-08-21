//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

void countWordsInLine(char *line, int *wordCount) {
    int inWord = 0; // Tracks if we are currently in a word
    char currentWord[MAX_WORD_LENGTH];
    int currentWordLength = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isspace(line[i])) {
            if (inWord) {
                // We just left a word
                currentWord[currentWordLength] = '\0'; // Null terminate current word
                if (currentWordLength > 0) {
                    printf("Found a word: %s\n", currentWord);
                }
                inWord = 0; // We're no longer in a word
                currentWordLength = 0; // Reset the current word length
            }
        } else {
            // We're inside a word
            inWord = 1;
            currentWord[currentWordLength] = line[i];
            currentWordLength++;
        }
    }

    // Handle the last word in the line
    if (inWord) {
        currentWord[currentWordLength] = '\0'; // Null terminate current word
        printf("Found a word: %s\n", currentWord);
    }

    if (*wordCount < 0) {
        printf("Warning: Word count cannot be negative! Resetting to 0.\n");
        *wordCount = 0;
    }

    *wordCount += (currentWordLength > 0) ? 1 : 0; // Increment word count
}

void countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading! Maybe it's hiding under a rock?\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int totalWordCount = 0;

    while (fgets(line, sizeof(line), file)) {
        int wordCount = 0;
        countWordsInLine(line, &wordCount);
        totalWordCount += wordCount;
        printf("This line has %d words. Total so far: %d words!\n", wordCount, totalWordCount);
    }

    fclose(file);
    printf("The final word count is: %d. Feel free to brag about it at cocktail parties!\n", totalWordCount);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n\nWarning: Not reading the file could lead to unusual cravings for pizza!\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("Welcome to the Word Count Tool 3000! The only tool that counts words and your patience!\n");
    countWordsInFile(argv[1]);
    printf("Thank you for using Word Count Tool 3000! Come again and bring a friend... or a word!\n");

    return EXIT_SUCCESS;
}