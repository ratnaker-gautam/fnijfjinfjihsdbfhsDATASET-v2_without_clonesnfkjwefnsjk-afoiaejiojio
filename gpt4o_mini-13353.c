//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

WordFrequency wordList[MAX_WORDS];
int wordCount = 0;

// Function to check if a word already exists in the word frequency list
int wordExists(const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            return i;
        }
    }
    return -1; // word does not exist
}

// Recursive function to process each word and update the frequency list
void processWord(const char *word, int index) {
    if (index >= wordCount) {
        // If we reach the end of the list, add the new word
        if (wordCount < MAX_WORDS) {
            strncpy(wordList[wordCount].word, word, MAX_WORD_LENGTH);
            wordList[wordCount].count = 1;
            wordCount++;
        }
        return;
    }

    // If the word exists, increment the count
    if (strcmp(wordList[index].word, word) == 0) {
        wordList[index].count++;
    } else {
        processWord(word, index + 1); // Recurse to the next word in the frequency list
    }
}

// Function to read from the file and extract words
void readFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    
    while (fscanf(file, "%49s", word) == 1) {
        int index = wordExists(word);
        if (index != -1) {
            wordList[index].count++;
        } else {
            processWord(word, 0); // Start processing for the new word
        }
    }

    fclose(file);
}

// Function to print the word frequencies
void printWordFrequencies() {
    printf("Word Frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readFile(argv[1]); // Read content from the specified file
    printWordFrequencies(); // Print the counted word frequencies

    return EXIT_SUCCESS;
}