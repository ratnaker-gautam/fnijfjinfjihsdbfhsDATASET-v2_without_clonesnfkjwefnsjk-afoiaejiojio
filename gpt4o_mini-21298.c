//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME_LENGTH 256
#define MAX_LINE_LENGTH 1024

void analyzeFile(const char *filename);
void printMetadata(int lineCount, int wordCount, int charCount);

int main() {
    char filename[MAX_FILENAME_LENGTH];

    printf("Hello curious mind! Let's explore the metadata of a text file.\n");
    printf("Please enter the name of the file you'd like to analyze (include .txt): ");
    
    fgets(filename, MAX_FILENAME_LENGTH, stdin);
    
    // Remove newline character if it exists
    filename[strcspn(filename, "\n")] = 0;

    analyzeFile(filename);

    return 0;
}

void analyzeFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Oops! The file '%s' could not be opened. Please check the filename and try again.\n", filename);
        return;
    }

    int lineCount = 0, wordCount = 0, charCount = 0;
    char line[MAX_LINE_LENGTH];

    printf("Great! Let's start analyzing the content of '%s'.\n\n", filename);

    while (fgets(line, sizeof(line), file)) {
        // Count lines
        lineCount++;

        // Count characters, excluding the newline
        charCount += strlen(line);

        // Count words
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            wordCount++;
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
    printMetadata(lineCount, wordCount, charCount);
}

void printMetadata(int lineCount, int wordCount, int charCount) {
    printf("Here are the fascinating findings from your file:\n");
    printf("- Total lines: %d\n", lineCount);
    printf("- Total words: %d\n", wordCount);
    printf("- Total characters (including spaces): %d\n", charCount);
    
    printf("\nIsn't it intriguing how much information you can uncover from just a text file?\n");
    printf("If you want to analyze another file, you can restart the program. Happy exploring!\n");
}