//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_FILENAME 256

// Structure to hold the counts
typedef struct {
    int lines;
    int words;
    int characters;
} WordCount;

// Function prototypes
void countWordsInFile(const char *filename, WordCount *wc);
void displayResults(const WordCount *wc, const char *filename);

int main(int argc, char *argv[]) {
    // Ensure correct usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    // Initialize the WordCount structure
    WordCount wc = {0, 0, 0};
    countWordsInFile(argv[1], &wc);
    
    // Display the results neatly
    displayResults(&wc, argv[1]);

    return EXIT_SUCCESS;
}

// Function to count lines, words and characters in a file
void countWordsInFile(const char *filename, WordCount *wc) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char ch;
    int inWord = 0; // tracks whether we are inside a word

    while ((ch = fgetc(file)) != EOF) {
        // Increment character count
        wc->characters++;

        // Check if it's a newline character
        if (ch == '\n') {
            wc->lines++;
        }

        // Check if the character is a whitespace
        if (isspace(ch)) {
            if (inWord) {
                wc->words++;
                inWord = 0; // mark end of a word
            }
        } else {
            inWord = 1; // mark the start of a word
        }
    }

    // If the last character was part of a word, count it
    if (inWord) {
        wc->words++;
    }

    fclose(file); // Close the file
}

// Function to display the results of the word count
void displayResults(const WordCount *wc, const char *filename) {
    printf("Word Count for: %s\n", filename);
    printf("--------------------------\n");
    printf("Lines: %d\n", wc->lines);
    printf("Words: %d\n", wc->words);
    printf("Characters: %d\n", wc->characters);
    printf("--------------------------\n");
}