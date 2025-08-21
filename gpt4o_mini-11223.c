//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold word and its count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Function prototypes
void toLowercase(char *str);
int addWord(WordFrequency words[], int *size, const char *word);
void sortWords(WordFrequency words[], int size);
void printWordFrequencies(const WordFrequency words[], int size);
void processFile(const char *filename);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processFile(argv[1]);
    return EXIT_SUCCESS;
}

// Function to convert a string to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to add a word to the array and count its frequency
int addWord(WordFrequency words[], int *size, const char *word) {
    for (int i = 0; i < *size; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return *size; // Word already exists, count incremented
        }
    }
    
    // New word, add it to the array
    strncpy(words[*size].word, word, MAX_WORD_LENGTH);
    words[*size].word[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
    words[*size].count = 1;
    (*size)++;
    return *size;
}

// Function to sort words by frequency
void sortWords(WordFrequency words[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (words[j].count < words[j + 1].count) {
                WordFrequency temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

// Function to print the word frequencies
void printWordFrequencies(const WordFrequency words[], int size) {
    printf("Word Frequencies:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

// Main file processing function
void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    WordFrequency words[MAX_WORDS];
    int size = 0;

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        toLowercase(word);
        addWord(words, &size, word);
    }

    fclose(file);

    // Sort and print the word frequencies
    sortWords(words, size);
    printWordFrequencies(words, size);
}