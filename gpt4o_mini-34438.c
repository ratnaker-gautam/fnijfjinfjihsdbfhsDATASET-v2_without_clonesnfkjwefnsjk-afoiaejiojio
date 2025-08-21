//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024

// Function to check if a character is a delimiter
bool isDelimiter(char ch) {
    return (ch == ' ' || ch == '\n' || ch == '\t' || ch == ',' || ch == '.' || ch == '?' || ch == '!' || ch == ';' || ch == ':' || ch == '-' || ch == '\"' || ch == '\'');
}

// Function to count words in a line
int countWords(const char *line) {
    int words = 0;
    bool inWord = false;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isDelimiter(line[i])) {
            if (inWord) {
                words++;
                inWord = false;
            }
        } else {
            inWord = true;
        }
    }

    // Check if the line ends with a word
    if (inWord) {
        words++;
    }

    return words;
}

// Function to get the total number of words in a file
int countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    while (fgets(line, sizeof(line), file)) {
        totalWords += countWords(line);
    }

    fclose(file);
    return totalWords;
}

// Function to display help information
void displayHelp() {
    printf("Word Count Tool\n");
    printf("----------------\n");
    printf("Usage: ./wordcount <filename>\n");
    printf("Counts the number of words in the specified file.\n");
    printf("Delimiters: spaces, new lines, tabs, punctuation marks.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayHelp();
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    
    int totalWords = countWordsInFile(filename);
    
    if (totalWords < 0) {
        return EXIT_FAILURE; // Error already printed in the function
    }
    
    printf("Total number of words in '%s': %d\n", filename, totalWords);
    
    return EXIT_SUCCESS;
}