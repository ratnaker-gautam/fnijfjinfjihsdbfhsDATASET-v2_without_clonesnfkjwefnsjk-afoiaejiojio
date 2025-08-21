//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function prototypes
void analyzeText(FILE *file);
void printHistogram(int wordLengths[], int totalWords);
void toLowerCase(char *str);

int main(int argc, char *argv[]) {
    // Check for correct usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <textfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Attempt to open the file
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    // Analyze the text file
    analyzeText(file);

    // Close the file
    fclose(file);
    return EXIT_SUCCESS;
}

// Function to analyze text
void analyzeText(FILE *file) {
    char word[MAX_WORD_LENGTH];
    int countLines = 0, countWords = 0, countCharacters = 0;
    int wordLengths[MAX_WORD_LENGTH] = {0}; // Initialize word lengths to zero
    char ch;

    // Read character by character from the file
    while ((ch = fgetc(file)) != EOF) {
        countCharacters++;
        
        // Count lines
        if (ch == '\n') {
            countLines++;
        }
        
        // Check if character is a letter or a digit
        if (isalnum(ch)) {
            // Collect the word
            int len = 0;
            do {
                if (len < MAX_WORD_LENGTH - 1) {
                    word[len++] = ch;
                }
                ch = fgetc(file);
                countCharacters++;
            } while (isalnum(ch));
            
            word[len] = '\0'; // Null terminate the word
            toLowerCase(word); // Convert word to lower case
            
            // Count the word
            if (len > 0) {
                countWords++;
                wordLengths[len]++;
            }
            
        }
    }

    // Print results
    printf("Total characters: %d\n", countCharacters);
    printf("Total words: %d\n", countWords);
    printf("Total lines: %d\n", countLines);
    printHistogram(wordLengths, countWords);
}

// Function to print a histogram of word lengths
void printHistogram(int wordLengths[], int totalWords) {
    printf("\nHistogram of word lengths:\n");
    for (int i = 1; i < MAX_WORD_LENGTH; i++) {
        if (wordLengths[i] > 0) {
            printf("Length %2d: ", i);
            for (int j = 0; j < wordLengths[i]; j++) {
                putchar('*'); // Print asterisks for each word of that length
            }
            printf(" (%d)\n", wordLengths[i]);
        }
    }
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}