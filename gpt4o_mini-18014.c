//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_BUFFER_SIZE 1024

// Struct to hold word statistics
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function prototypes
void addWord(WordCount *words, int *wordIndex, const char *newWord);
void printStats(WordCount *words, int wordCount);
void processFile(const char *filename);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    processFile(argv[1]);
    
    return 0;
}

// Function to process the input file
void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_BUFFER_SIZE];
    WordCount words[MAX_BUFFER_SIZE] = {0};
    int wordIndex = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \n\r\t,.!?;");
        while (token) {
            addWord(words, &wordIndex, token);
            token = strtok(NULL, " \n\r\t,.!?;");
        }
    }

    fclose(file);
    printStats(words, wordIndex);
}

// Function to add or update the word count
void addWord(WordCount *words, int *wordIndex, const char *newWord) {
    // Convert to lowercase for uniformity
    char word[MAX_WORD_LENGTH];
    strncpy(word, newWord, MAX_WORD_LENGTH);
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }

    for (int i = 0; i < *wordIndex; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    // If word not found, add to the list
    strncpy(words[*wordIndex].word, word, MAX_WORD_LENGTH);
    words[*wordIndex].count = 1;
    (*wordIndex)++;
}

// Function to print the word count statistics
void printStats(WordCount *words, int wordCount) {
    printf("\nWord Count Statistics:\n");
    printf("------------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    printf("------------------------\n");
    printf("Total unique words: %d\n", wordCount);
}