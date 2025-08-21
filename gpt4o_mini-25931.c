//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

// Structure to hold a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Function to check if the word exists in the array
int findWord(WordFrequency *wordArray, int size, const char *word) {
    for (int i = 0; i < size; i++) {
        if (strcmp(wordArray[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to convert a string to lower case
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to count the frequency of words
void countWordFrequency(FILE *inputFile, WordFrequency *wordArray, int *size) {
    char word[MAX_WORD_LENGTH];
    *size = 0;

    while (fscanf(inputFile, "%49s", word) == 1) {
        toLowerCase(word); // Normalize the word to lower case

        int index = findWord(wordArray, *size, word);
        if (index == -1) {
            // New word found, add it to the array
            strcpy(wordArray[*size].word, word);
            wordArray[*size].count = 1;
            (*size)++;
        } else {
            // Existing word found, increment its count
            wordArray[index].count++;
        }
    }
}

// Function to print the word frequencies
void printWordFrequencies(const WordFrequency *wordArray, int size) {
    printf("Word Frequency:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
    }
}

// Main function
int main(int argc, char *argv[]) {
    WordFrequency wordArray[MAX_WORDS];
    int size = 0;

    FILE *inputFile;

    // Check if a file name is provided as a command line argument
    if (argc > 1) {
        inputFile = fopen(argv[1], "r");
        if (!inputFile) {
            perror("Error opening file");
            return EXIT_FAILURE;
        }
    } else {
        // Read from standard input
        inputFile = stdin;
        printf("Reading from standard input. Press Ctrl+D (Linux) or Ctrl+Z (Windows) to end input.\n");
    }

    // Count word frequencies
    countWordFrequency(inputFile, wordArray, &size);

    // Close the file if it was opened
    if (inputFile != stdin) {
        fclose(inputFile);
    }

    // Print word frequencies
    printWordFrequencies(wordArray, size);

    return EXIT_SUCCESS;
}