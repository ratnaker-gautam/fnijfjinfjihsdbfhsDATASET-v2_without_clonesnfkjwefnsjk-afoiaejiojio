//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

// Structure to hold words and their respective counts
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function prototypes
void initializeWordCounts(WordCount wordCounts[], int *wordCountSize);
void processInput(FILE *file, WordCount wordCounts[], int *wordCountSize);
void printWordCounts(WordCount wordCounts[], int wordCountSize);
int addWord(WordCount wordCounts[], int *wordCountSize, const char *word);
void freeResources(WordCount wordCounts[], int wordCountSize);

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordCount wordCounts[MAX_WORDS];
    int wordCountSize = 0;

    initializeWordCounts(wordCounts, &wordCountSize);

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    processInput(file, wordCounts, &wordCountSize);
    fclose(file);

    printWordCounts(wordCounts, wordCountSize);

    freeResources(wordCounts, wordCountSize);

    return EXIT_SUCCESS;
}

// Function to initialize word counts structure
void initializeWordCounts(WordCount wordCounts[], int *wordCountSize) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].count = 0;
        wordCounts[i].word[0] = '\0';
    }
    *wordCountSize = 0;
}

// Function to process input from the file
void processInput(FILE *file, WordCount wordCounts[], int *wordCountSize) {
    char buffer[MAX_WORD_LENGTH];
    while (fscanf(file, " %1023s", buffer) == 1) {
        // Remove punctuation from the word
        char cleanWord[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (isalpha(buffer[i])) {
                cleanWord[j++] = tolower(buffer[i]);
            }
        }
        cleanWord[j] = '\0';

        // Add the clean word to the counts
        addWord(wordCounts, wordCountSize, cleanWord);
    }
}

// Function to add a word to the word counts
int addWord(WordCount wordCounts[], int *wordCountSize, const char *word) {
    for (int i = 0; i < *wordCountSize; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return 0;
        }
    }

    // If we reach here, the word is new
    if (*wordCountSize < MAX_WORDS) {
        strncpy(wordCounts[*wordCountSize].word, word, MAX_WORD_LENGTH);
        wordCounts[*wordCountSize].count = 1;
        (*wordCountSize)++;
        return 1;
    }
    
    return -1; // No space left to add a new word
}

// Function to print the word counts
void printWordCounts(WordCount wordCounts[], int wordCountSize) {
    printf("Word Count Results:\n");
    printf("-------------------\n");
    for (int i = 0; i < wordCountSize; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

// Function to free any resources (if applicable)
void freeResources(WordCount wordCounts[], int wordCountSize) {
    // No dynamic memory is used in this implementation but could add cleanup if needed
}