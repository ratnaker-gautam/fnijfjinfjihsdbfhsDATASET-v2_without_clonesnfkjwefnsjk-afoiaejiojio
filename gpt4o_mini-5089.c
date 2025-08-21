//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Structure to hold word count statistics
typedef struct {
    int lines;
    int words;
    int characters;
} WordCount;

// Function prototypes
void countWordsInFile(const char *filename, WordCount *wc);
void printUsage();
int isWordChar(char c);

int main(int argc, char *argv[]) {
    WordCount wc = {0, 0, 0};

    // Check for correct number of arguments
    if (argc != 2) {
        printUsage();
        return 1;
    }

    const char *filename = argv[1];
    countWordsInFile(filename, &wc);

    // Print results
    printf("File: %s\n", filename);
    printf("Lines: %d\n", wc.lines);
    printf("Words: %d\n", wc.words);
    printf("Characters: %d\n", wc.characters);

    return 0;
}

// Function to count words, lines, and characters in a file
void countWordsInFile(const char *filename, WordCount *wc) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        wc->lines++;

        char *ptr = line;
        int inWord = 0;

        // Count characters and words in each line
        for (int i = 0; line[i] != '\0'; i++) {
            wc->characters++;

            if (isWordChar(line[i])) {
                if (!inWord) {
                    inWord = 1;
                    wc->words++;
                }
            } else {
                inWord = 0;
            }
        }
    }

    fclose(file);
}

// Function to check if a character is part of a word
int isWordChar(char c) {
    return isalnum(c) || c == '_' || c == '-';
}

// Function to print usage instructions
void printUsage() {
    printf("Usage: wordcount <filename>\n");
    printf("Counts the number of lines, words, and characters in the specified file.\n");
    printf("Example: wordcount example.txt\n");
}