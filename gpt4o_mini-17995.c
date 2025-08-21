//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME_LENGTH 256
#define BUFFER_SIZE 1024

// Function prototypes
void getFileName(char *filename);
FILE* openFile(const char *filename);
void analyzeFile(FILE *file, int *lineCount, int *wordCount, int *charCount);
void printStatistics(int lines, int words, int chars);
void closeFile(FILE *file);

int main() {
    char filename[MAX_FILENAME_LENGTH];
    int lines = 0, words = 0, chars = 0;

    getFileName(filename);
    
    FILE *file = openFile(filename);
    analyzeFile(file, &lines, &words, &chars);
  
    printStatistics(lines, words, chars);
    closeFile(file);

    return 0;
}

void getFileName(char *filename) {
    printf("Enter the name of the file to analyze: ");
    fgets(filename, MAX_FILENAME_LENGTH, stdin);
    // Remove newline character if exists
    filename[strcspn(filename, "\n")] = 0;
}

FILE* openFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    return file;
}

void analyzeFile(FILE *file, int *lineCount, int *wordCount, int *charCount) {
    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, file)) {
        (*lineCount)++;
        int inWord = 0; // To check if we are currently in a word
        for (int i = 0; buffer[i] != '\0'; i++) {
            (*charCount)++;
            if (isspace(buffer[i])) {
                if (inWord) {
                    (*wordCount)++;
                    inWord = 0;
                }
            } else {
                inWord = 1;
            }
        }
        if (inWord) {
            (*wordCount)++; // For the last word if line doesn't end with whitespace
        }
    }
}

void printStatistics(int lines, int words, int chars) {
    printf("File Statistics:\n");
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", chars);
}

void closeFile(FILE *file) {
    if (file) {
        fclose(file);
    }
}