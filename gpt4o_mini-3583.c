//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A tale of words and mysteries
#define BUFFER_SIZE 1024

// Function declarations
void countWords(const char *filename);
void findWordCount(const char *line, int *wordCount, int *characterCount);
void displayResults(int totalWords, int totalCharacters);

int main(int argc, char *argv[]) {
    // The curious case of the word count tool
    if(argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // The name of the document is provided, let us investigate
    countWords(argv[1]);
    
    return 0;
}

// Function to count words in a file
void countWords(const char *filename) {
    FILE *file;
    char line[BUFFER_SIZE];
    int totalWords = 0;
    int totalCharacters = 0;

    // Open the file for reading
    file = fopen(filename, "r");
    if(file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'.\n", filename);
        return;
    }

    // Analyzing each line of the text
    while(fgets(line, sizeof(line), file)) {
        int wordCount = 0;
        int characterCount = 0;
        findWordCount(line, &wordCount, &characterCount);
        totalWords += wordCount;
        totalCharacters += characterCount;
    }

    // Report our findings
    fclose(file);
    displayResults(totalWords, totalCharacters);
}

// Function to find word and character counts in a single line
void findWordCount(const char *line, int *wordCount, int *characterCount) {
    const char *ptr = line;
    int inWord = 0;

    // Count characters and words
    while(*ptr) {
        (*characterCount)++;
        if(*ptr == ' ' || *ptr == '\n' || *ptr == '\t') {
            if(inWord) {
                inWord = 0;
                (*wordCount)++;
            }
        } else {
            inWord = 1;
        }
        ptr++;
    }
    
    // If we ended in a word, count it
    if(inWord) {
        (*wordCount)++;
    }
}

// Function to display the results of the investigation
void displayResults(int totalWords, int totalCharacters) {
    printf("The results of our literary analysis are as follows:\n");
    printf("Total words counted: %d\n", totalWords);
    printf("Total characters counted (including spaces): %d\n", totalCharacters);
}