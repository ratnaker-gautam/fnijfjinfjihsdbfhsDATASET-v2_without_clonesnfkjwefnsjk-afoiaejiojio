//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: irregular
#include <stdio.h>      // For basic I/O operations
#include <stdlib.h>     // For dynamic memory management
#include <string.h>     // For string manipulation
#include <ctype.h>      // For character operations

#define MAX_LINE_LENGTH 1024 // Max characters in one line

// Function to count words in a line
int countWords(const char *line) {
    int count = 0;
    int inWord = 0;
    
    while (*line) {
        if (isspace(*line)) {
            inWord = 0; // End of a word
        } else {
            if (inWord == 0) {
                count++; // Found a new word
                inWord = 1; 
            }
        }
        line++;
    }
    
    return count;
}

// Function to print the total word count from a file
void printWordCount(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open the file!");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    int totalWords = 0;
    
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        totalWords += countWords(line);
    }
    
    fclose(file); // Always a good idea to close the file
    printf("Total words in the file '%s': %d\n", filename, totalWords);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        // If no filename is provided
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    // Iterate through all provided filenames
    for (int i = 1; i < argc; i++) {
        printf("\nProcessing file: %s\n", argv[i]);
        printWordCount(argv[i]);
    }
    
    return 0; // Exit successfully
}

// It's a handy tool to count the words without any hassle.