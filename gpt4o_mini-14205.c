//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
void countWordsInLine(const char *line, int *wordCount, int *charCount);
void printSummary(int totalWords, int totalLines, int totalChars);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    int totalWords = 0;
    int totalLines = 0;
    int totalChars = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file) != NULL) {
        totalLines++; // Increment line count
        
        int wordCount = 0;
        int charCount = 0;
        countWordsInLine(line, &wordCount, &charCount);
        
        totalWords += wordCount; // Update total words
        totalChars += charCount;  // Update total characters
    }

    fclose(file);
    printSummary(totalWords, totalLines, totalChars);

    return EXIT_SUCCESS;
}

// Function to count words and characters in a line
void countWordsInLine(const char *line, int *wordCount, int *charCount) {
    int inWord = 0;
    *charCount = 0; // Initialize character count

    for (const char *ptr = line; *ptr != '\0'; ptr++) {
        if (isalpha(*ptr) || *ptr == '\'') {
            (*charCount)++; // Increment character count for valid characters
            if (!inWord) {
                inWord = 1; // We are in a word
                (*wordCount)++; // Increment word count
            }
        } else {
            inWord = 0; // Not in a word if we hit a space or punctuation
        }
    }
}

// Function to print the summary of the counts
void printSummary(int totalWords, int totalLines, int totalChars) {
    printf("File Summary:\n");
    printf("--------------\n");
    printf("Total Lines: %d\n", totalLines);
    printf("Total Words: %d\n", totalWords);
    printf("Total Characters: %d\n", totalChars);
}