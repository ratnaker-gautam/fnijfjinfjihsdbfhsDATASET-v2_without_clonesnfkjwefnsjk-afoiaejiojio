//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function prototypes
void toLowerCase(char *word);
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]);
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize);
void checkSpelling(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dictSize);
void suggestCorrections(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize);

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    const char *dictFileName = "dictionary.txt"; // Change to your dictionary path
    const char *textFileName = "input.txt"; // Change to your input text file

    int dictSize = loadDictionary(dictFileName, dictionary);
    
    if (dictSize == -1) {
        printf("Error loading dictionary.\n");
        return 1;
    }
    
    checkSpelling(textFileName, dictionary, dictSize);
    return 0;
}

// Function to convert a word to lowercase
void toLowerCase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to load the dictionary from a file
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1; // Return -1 on error
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < DICTIONARY_SIZE) {
        dictionary[count][strcspn(dictionary[count], "\n")] = 0; // Remove newline character
        toLowerCase(dictionary[count]); // Convert to lowercase
        count++;
    }
    fclose(file);
    return count; // Return the number of words loaded
}

// Function to check if a word exists in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to check spelling in a text file
void checkSpelling(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening the text file.\n");
        return;
    }

    char word[MAX_WORD_LENGTH];
    printf("Checking spelling in %s...\n", filename);
    
    while (fscanf(file, "%s", word) != EOF) {
        toLowerCase(word); // Convert word to lowercase
        if (!isWordInDictionary(word, dictionary, dictSize)) {
            printf("Misspelled word: %s\n", word);
            suggestCorrections(word, dictionary, dictSize);
        }
    }
    fclose(file);
}

// Function to suggest corrections for a misspelled word
void suggestCorrections(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    printf("Suggestions for '%s':\n", word);
    for (int i = 0; i < dictSize && i < 10; i++) { // Limit suggestions to 10
        if (strncmp(word, dictionary[i], 3) == 0) { // Simple prefix match
            printf(" - %s\n", dictionary[i]);
        }
    }
    printf("\n");
}