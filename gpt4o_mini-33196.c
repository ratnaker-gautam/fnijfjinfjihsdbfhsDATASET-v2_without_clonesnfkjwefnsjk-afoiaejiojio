//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to convert a string to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, const char dictionary[][MAX_WORD_LENGTH], int dictionarySize) {
    for (int i = 0; i < dictionarySize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to load dictionary from a file
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open dictionary file");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%99s", dictionary[count]) != EOF && count < DICTIONARY_SIZE) {
        toLowercase(dictionary[count]);
        count++;
    }
    fclose(file);
    return count; // Return number of words loaded
}

// Function to check spelling of input words
void checkSpelling(const char *inputFile, const char dictionary[][MAX_WORD_LENGTH], int dictionarySize) {
    FILE *file = fopen(inputFile, "r");
    if (file == NULL) {
        perror("Could not open input file");
        return;
    }

    char word[MAX_WORD_LENGTH];
    printf("Misspelled words:\n");

    while (fscanf(file, "%99s", word) != EOF) {
        toLowercase(word);
        if (!isWordInDictionary(word, dictionary, dictionarySize)) {
            printf("%s\n", word);
        }
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dictionary_file> <input_file>\n", argv[0]);
        return 1;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictionarySize = loadDictionary(argv[1], dictionary);
    if (dictionarySize == 0) {
        printf("Dictionary is empty or could not be loaded.\n");
        return 1;
    }

    checkSpelling(argv[2], dictionary, dictionarySize);
    return 0;
}