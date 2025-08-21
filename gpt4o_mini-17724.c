//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
void countWordsInLine(const char *line, int *wordCount, int *charCount);
void printCountSummary(int totalLines, int totalWords, int totalChars);

int main(int argc, char *argv[]) {
    // Starting the journey! Let's check if we have a file to explore.
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int totalWords = 0, totalChars = 0, totalLines = 0;

    // Let's dive into the text line by line
    while (fgets(line, sizeof(line), file)) {
        // Let's count the lines!
        totalLines++;

        // Count words and characters in the current line
        int wordsInLine = 0, charsInLine = 0;
        countWordsInLine(line, &wordsInLine, &charsInLine);
        
        // Update our totals
        totalWords += wordsInLine;
        totalChars += charsInLine;
    }

    // Printing our results
    printCountSummary(totalLines, totalWords, totalChars);

    // It's time to clean up and close the file
    fclose(file);
    return 0;
}

// Function to count words and characters in a line
void countWordsInLine(const char *line, int *wordCount, int *charCount) {
    bool inWord = false;
    *charCount = 0;

    for (const char *ptr = line; *ptr != '\0'; ptr++) {
        // Count characters
        if (!isspace(*ptr)) {
            (*charCount)++;
        }

        // Check for word boundaries
        if (isspace(*ptr) || *ptr == '\n') {
            if (inWord) {
                inWord = false; // We just exited a word
                (*wordCount)++;
            }
        } else {
            inWord = true; // We are inside a word
        }
    }

    // If line ends with a word, count it
    if (inWord) {
        (*wordCount)++;
    }
}

// Function to print the final word count summary
void printCountSummary(int totalLines, int totalWords, int totalChars) {
    printf("\n--- Word Count Summary ---\n");
    printf("Total Lines: %d\n", totalLines);
    printf("Total Words: %d\n", totalWords);
    printf("Total Characters: %d\n", totalChars);
    printf("--------------------------\n");
}