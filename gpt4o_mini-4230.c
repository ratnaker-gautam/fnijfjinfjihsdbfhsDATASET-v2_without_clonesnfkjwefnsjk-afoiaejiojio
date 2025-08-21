//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants for maximum sizes
#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

// Structure to hold the word and its count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function declarations
void processFile(const char *filename);
void addWord(WordCount *wordCounts, int *size, const char *word);
void printWordCounts(WordCount *wordCounts, int size);

int main() {
    // The last remnants of the old world lie at our feet
    printf("Welcome to the remains of Post-Apocalyptic Word Processor\n");
    printf("In this broken world, we shall count the words...\n");

    // Process the input file
    processFile("survivors_journal.txt");

    return 0;
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("The journal could not be found in the ashes...\n");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORDS] = {0};
    int wordCountSize = 0;

    // Reading the journal line by line
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            // Ignore empty tokens and punctuation
            if (strlen(token) > 0) {
                addWord(wordCounts, &wordCountSize, token);
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);

    // Unsaber the results from the darkness
    printf("Word Count Results from the Survivors' Journal:\n");
    printWordCounts(wordCounts, wordCountSize);
}

void addWord(WordCount *wordCounts, int *size, const char *word) {
    // Loop through existing words to find a match
    for (int i = 0; i < *size; ++i) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }

    // If the word is new, add it to the list
    if (*size < MAX_WORDS) {
        strcpy(wordCounts[*size].word, word);
        wordCounts[*size].count = 1;
        (*size)++;
    } else {
        printf("Warning: Word limit reached! Some words might be lost...\n");
    }
}

void printWordCounts(WordCount *wordCounts, int size) {
    // Print the counts in a grim fashion
    for (int i = 0; i < size; ++i) {
        printf("Word: '%s', Count: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}