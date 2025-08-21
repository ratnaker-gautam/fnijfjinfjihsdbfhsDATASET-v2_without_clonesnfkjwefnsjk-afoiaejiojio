//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Struct to hold individual word data
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Function declarations
void countWords(const char *filename, Word *wordList, int *wordCount);
void printWordCounts(Word *wordList, int wordCount);
int findWord(Word *wordList, int wordCount, const char *word);
void cleanInputBuffer(FILE *stream);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Array to hold unique words and their counts
    Word wordList[MAX_WORDS];
    int wordCount = 0;

    // Count words in the given file
    countWords(argv[1], wordList, &wordCount);

    // Print the counts
    printWordCounts(wordList, wordCount);

    return 0;
}

// Function to count words from a file
void countWords(const char *filename, Word *wordList, int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%49s", word) == 1) {
        // Check if the word is already in the list
        int index = findWord(wordList, *wordCount, word);
        if (index != -1) {
            // Increment count if found
            wordList[index].count++;
        } else {
            // Add new word to the list
            strncpy(wordList[*wordCount].word, word, MAX_WORD_LENGTH);
            wordList[*wordCount].count = 1;
            (*wordCount)++;
            if (*wordCount >= MAX_WORDS) {
                fprintf(stderr, "Maximum word count reached.\n");
                break;
            }
        }
    }

    fclose(file);
}

// Function to print word counts
void printWordCounts(Word *wordList, int wordCount) {
    printf("Word Count Summary:\n");
    printf("--------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%-20s: %d\n", wordList[i].word, wordList[i].count);
    }
}

// Function to find a word in the list
int findWord(Word *wordList, int wordCount, const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            return i; // Word found, return index
        }
    }
    return -1; // Word not found
}

// Function to clean the input buffer
void cleanInputBuffer(FILE *stream) {
    int c;
    while ((c = fgetc(stream)) != '\n' && c != EOF);
}