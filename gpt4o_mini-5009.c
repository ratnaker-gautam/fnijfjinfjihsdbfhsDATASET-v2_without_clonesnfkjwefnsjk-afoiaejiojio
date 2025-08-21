//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_FILE "dictionary.txt"
#define BUFFER_SIZE 1024

// Function declarations
int loadDictionary(char dictionary[][MAX_WORD_LENGTH]);
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize);
void cleanup(char *word);
void processFile(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dictSize);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char dictionary[1000][MAX_WORD_LENGTH];
    int dictSize = loadDictionary(dictionary);

    if (dictSize == -1) {
        fprintf(stderr, "Error loading dictionary.\n");
        return 1;
    }

    processFile(argv[1], dictionary, dictSize);

    return 0;
}

// Load the dictionary words into an array
int loadDictionary(char dictionary[][MAX_WORD_LENGTH]) {
    FILE *dictFile = fopen(DICTIONARY_FILE, "r");
    if (!dictFile) {
        perror("Could not open dictionary file");
        return -1;
    }

    int index = 0;
    while (fscanf(dictFile, "%99s", dictionary[index]) == 1) {
        index++;
        if (index >= 1000) {
            break;
        }
    }

    fclose(dictFile);
    return index;
}

// Check if a given word is present in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Clean up the word by removing punctuation
void cleanup(char *word) {
    char *src, *dst;
    src = dst = word;

    while (*src) {
        if (isalpha(*src) || isspace(*src)) {
            *dst++ = *src; // Copy alphabetical characters
        }
        src++;
    }
    *dst = '\0'; // Null-terminate the cleaned word
}

// Process the input file and check each word
void processFile(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    FILE *inputFile = fopen(filename, "r");
    if (!inputFile) {
        perror("Could not open input file");
        return;
    }

    char buffer[BUFFER_SIZE];
    char word[MAX_WORD_LENGTH];

    while (fgets(buffer, BUFFER_SIZE, inputFile)) {
        char *token = strtok(buffer, " \n");
        while (token) {
            cleanup(token); // Clean up punctuation
            if (strlen(token) > 0 && !isWordInDictionary(token, dictionary, dictSize)) {
                printf("Misspelled word: %s\n", token);
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(inputFile);
}