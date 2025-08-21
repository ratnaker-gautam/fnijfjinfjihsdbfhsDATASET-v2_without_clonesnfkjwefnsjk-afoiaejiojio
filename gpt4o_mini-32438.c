//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount wordList[MAX_WORDS];
int uniqueWords = 0;

void insertWord(const char *word) {
    // Explore the neon-lit alleys of words
    for (int i = 0; i < uniqueWords; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            wordList[i].count++;
            return;
        }
    }

    // Never seen this word before, welcome it to the network
    strncpy(wordList[uniqueWords].word, word, MAX_WORD_LENGTH);
    wordList[uniqueWords].count = 1;
    uniqueWords++;
}

void printWordFrequencies() {
    // Glimpse at the digital aftermath
    printf("=== Word Frequency Report ===\n");
    for (int i = 0; i < uniqueWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
    printf("=============================\n");
}

bool isWordCharacter(char c) {
    // Validate the character as a part of a word
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void processFile(const char *filename) {
    // Handle the matrix of text files
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Failed to open file: %s\n", filename);
        return;
    }

    char buffer[MAX_WORD_LENGTH];
    int index = 0;
    char ch;

    while ((ch = fgetc(file)) != EOF) {
        if (isWordCharacter(ch)) {
            buffer[index++] = tolower(ch); // Convert to lowercase for uniformity
            if (index >= MAX_WORD_LENGTH - 1) {
                buffer[index] = '\0'; // Prevent buffer overflow
                insertWord(buffer);
                index = 0; // Reset index for the next word
            }
        } else if (index > 0) {
            buffer[index] = '\0'; // Null-terminate the word
            insertWord(buffer);
            index = 0; // Reset index for the next word
        }
    }

    // Catch any lingering word in the buffer
    if (index > 0) {
        buffer[index] = '\0';
        insertWord(buffer);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    // Echoing the neon signs in the city of code
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Process the input file as a data dump
    for (int i = 1; i < argc; i++) {
        printf("Processing file: %s...\n", argv[i]);
        processFile(argv[i]);
    }

    // Display the results
    printWordFrequencies();

    // Clear memory (if dynamically allocated in future implementations)
    return 0;
}