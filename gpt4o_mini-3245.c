//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000
#define DICTIONARY_FILE "dictionary.txt"

int loadDictionary(const char *filename, char dictionary[MAX_NUM_WORDS][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open dictionary file: %s\n", filename);
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL) {
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0'; // remove newline
        count++;
        if (count >= MAX_NUM_WORDS) break; // prevent overflow
    }

    fclose(file);
    return count;
}

int isWordInDictionary(const char *word, char dictionary[MAX_NUM_WORDS][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) { // case insensitive comparison
            return 1; // word found
        }
    }
    return 0; // word not found
}

void spellCheck(const char *inputFile, char dictionary[MAX_NUM_WORDS][MAX_WORD_LENGTH], int dictSize) {
    FILE *file = fopen(inputFile, "r");
    if (file == NULL) {
        printf("Could not open input file: %s\n", inputFile);
        return;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, " %99s", word) == 1) {
        // Remove punctuation from the word
        char *cleanWord = word;
        while ((*cleanWord >= 33 && *cleanWord <= 47) ||
               (*cleanWord >= 58 && *cleanWord <= 64) ||
               (*cleanWord >= 91 && *cleanWord <= 96) ||
               (*cleanWord >= 123 && *cleanWord <= 126)) {
            cleanWord++;
        }
        cleanWord[strcspn(cleanWord, " ,.!?;:\n")] = '\0'; // Trim trailing punctuation

        if (!isWordInDictionary(cleanWord, dictionary, dictSize)) {
            printf("Misspelled word: %s\n", cleanWord);
        }
    }

    fclose(file);
}

int main() {
    char dictionary[MAX_NUM_WORDS][MAX_WORD_LENGTH];
    int dictSize = loadDictionary(DICTIONARY_FILE, dictionary);
    if (dictSize < 0) {
        return 1; // Exit if dictionary loading failed
    }

    char *inputFile = "input.txt"; // Sample input file
    spellCheck(inputFile, dictionary, dictSize);

    return 0;
}