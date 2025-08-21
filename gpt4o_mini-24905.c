//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
void countWordsLinesChars(FILE *file, int *wordCount, int *lineCount, int *charCount);
void printResults(const char *filename, int wordCount, int lineCount, int charCount); 
void displayUsage();

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayUsage();
        return 1;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return 1;
    }

    int wordCount = 0;
    int lineCount = 0;
    int charCount = 0;

    countWordsLinesChars(file, &wordCount, &lineCount, &charCount);
    fclose(file);
    
    printResults(filename, wordCount, lineCount, charCount);
    return 0;
}

void countWordsLinesChars(FILE *file, int *wordCount, int *lineCount, int *charCount) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        (*lineCount)++;  // Incrementing line count
        (*charCount) += strlen(line); // Incrementing character count
        
        char *token = strtok(line, " \t\n");
        while (token) {
            (*wordCount)++; // Incrementing word count
            token = strtok(NULL, " \t\n");
        }
    }
}

void printResults(const char *filename, int wordCount, int lineCount, int charCount) {
    printf("=== Word Count Results ===\n");
    printf("File: %s\n", filename);
    printf("Words: %d\n", wordCount);
    printf("Lines: %d\n", lineCount);
    printf("Characters: %d\n", charCount);
    printf("==========================\n");
}

void displayUsage() {
    printf("Usage: wordcount <filename>\n");
    printf("Count the number of words, lines, and characters in a specified text file.\n");
}