//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000

// Function declarations
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *wordCount);
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount);
void checkSpelling(const char *inputFile, char dictionary[][MAX_WORD_LENGTH], int wordCount);
void toLowerCase(char *str);

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount = 0;

    // Load the dictionary file
    loadDictionary("dictionary.txt", dictionary, &wordCount);

    // Check the spelling of the input file
    checkSpelling("input.txt", dictionary, wordCount);

    return 0;
}

void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*wordCount], MAX_WORD_LENGTH, file) && *wordCount < DICTIONARY_SIZE) {
        dictionary[*wordCount][strcspn(dictionary[*wordCount], "\n")] = '\0'; // Remove newline
        (*wordCount)++;
    }
    fclose(file);
}

int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void checkSpelling(const char *inputFile, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    FILE *file = fopen(inputFile, "r");
    if (!file) {
        fprintf(stderr, "Could not open input file: %s\n", inputFile);
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    int lineNumber = 0;

    while (fscanf(file, "%s", word) != EOF) {
        lineNumber++;
        toLowerCase(word);

        // Remove punctuation from the word
        char *cleanWord = word;
        while (*cleanWord && (ispunct(*cleanWord))) {
            cleanWord++;
        }

        // Check if the cleaned word is in the dictionary
        if (!isWordInDictionary(cleanWord, dictionary, wordCount)) {
            printf("Misspelled word: '%s' at line %d\n", cleanWord, lineNumber);
        }
    }

    fclose(file);
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}