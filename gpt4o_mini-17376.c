//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Prototype declarations
void processText(FILE *file, WordFrequency *wordFreq, int *uniqueWordsCount);
void toLowerCase(char *str);
int findWordIndex(const char *word, WordFrequency *wordFreq, int uniqueWordsCount);
void displayFrequencies(WordFrequency *wordFreq, int uniqueWordsCount);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordFrequency wordFreq[MAX_WORDS];
    int uniqueWordsCount = 0;

    processText(file, wordFreq, &uniqueWordsCount);

    fclose(file);

    displayFrequencies(wordFreq, uniqueWordsCount);

    return EXIT_SUCCESS;
}

// Function to process the text and count word frequencies
void processText(FILE *file, WordFrequency *wordFreq, int *uniqueWordsCount) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) != EOF) {
        toLowerCase(word);  // Normalize to lowercase

        int index = findWordIndex(word, wordFreq, *uniqueWordsCount);
        if (index == -1) {
            // New word found
            strcpy(wordFreq[*uniqueWordsCount].word, word);
            wordFreq[*uniqueWordsCount].count = 1;
            (*uniqueWordsCount)++;
        } else {
            // Existing word found
            wordFreq[index].count++;
        }
    }
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to find the index of a word in the array
int findWordIndex(const char *word, WordFrequency *wordFreq, int uniqueWordsCount) {
    for (int i = 0; i < uniqueWordsCount; i++) {
        if (strcmp(word, wordFreq[i].word) == 0) {
            return i;  // Found the word
        }
    }
    return -1;  // Word not found
}

// Function to display the frequency of each word
void displayFrequencies(WordFrequency *wordFreq, int uniqueWordsCount) {
    printf("Word Frequency Count:\n");
    printf("---------------------\n");
    for (int i = 0; i < uniqueWordsCount; i++) {
        printf("%s: %d\n", wordFreq[i].word, wordFreq[i].count);
    }
}