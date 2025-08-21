//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

// Function declarations
void countWordsAndLines(FILE *file);
void processInput(char *input);
int isSeparator(char ch);
void printResults(int wordCount, int lineCount, int charCount);

int main(int argc, char *argv[]) {
    if (argc < 2) { // No file provided, read from stdin
        printf("Word Count Tool - reading from standard input.\n");
        printf("Type text and press CTRL+D (EOF) to finish.\n");
        countWordsAndLines(stdin);
    } else { // Read from file given as argument
        for (int i = 1; i < argc; i++) {
            FILE *file = fopen(argv[i], "r");
            if (file == NULL) {
                perror("Error opening file");
                return EXIT_FAILURE;
            }
            printf("Word Count Tool - reading from file: %s\n", argv[i]);
            countWordsAndLines(file);
            fclose(file);
        }
    }
    return EXIT_SUCCESS;
}

// Function to count words, lines, and characters in the file
void countWordsAndLines(FILE *file) {
    char buffer[MAX_BUFFER_SIZE];
    int wordCount = 0, lineCount = 0, charCount = 0;

    while (fgets(buffer, MAX_BUFFER_SIZE, file)) {
        processInput(buffer);
        lineCount++;
        charCount += strlen(buffer);
    }

    // Printing results
    printResults(wordCount, lineCount, charCount);
}

// Function to process input line to count words
void processInput(char *input) {
    static int wordCount = 0; // Static to retain value between calls
    char *token = strtok(input, " \n\t"); // Tokenize based on space, newline, or tab

    while (token != NULL) {
        if (isSeparator(token[0])) {
            token = strtok(NULL, " \n\t");
            continue;
        }
        wordCount++; // Increment word count
        token = strtok(NULL, " \n\t"); // Continue tokenizing
    }
}

// Function to check if character is a separator
int isSeparator(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n';
}

// Function to print the final results
void printResults(int wordCount, int lineCount, int charCount) {
    printf("Total Words: %d\n", wordCount);
    printf("Total Lines: %d\n", lineCount);
    printf("Total Characters: %d\n", charCount);
}