//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000

// Function prototypes
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *size);
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int size);
void toLowercase(char *str);
void checkSpellingRecursive(FILE *file, char dictionary[][MAX_WORD_LENGTH], int dictSize);

// Main function
int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictSize = 0;

    // Load the dictionary from a file
    loadDictionary("dictionary.txt", dictionary, &dictSize);

    // Open the file to check spelling
    FILE *file = fopen("text.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for reading.\n");
        return EXIT_FAILURE;
    }

    // Start checking spelling recursively
    checkSpellingRecursive(file, dictionary, dictSize);

    fclose(file);
    return EXIT_SUCCESS;
}

// Function to load the dictionary from a file
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *size) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file.\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*size], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character from the word
        dictionary[*size][strcspn(dictionary[*size], "\n")] = '\0';
        (*size)++;
    }

    fclose(file);
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word is found in the dictionary
        }
    }
    return 0; // Word is not found
}

// Function to convert a string to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Recursive function to check spelling of each word in a file
void checkSpellingRecursive(FILE *file, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    char word[MAX_WORD_LENGTH];

    // Read a word from the file
    if (fscanf(file, "%s", word) == 1) {
        // Convert the word to lowercase
        toLowercase(word);

        // Check if the word is in the dictionary
        if (!isWordInDictionary(word, dictionary, dictSize)) {
            printf("Misspelled: %s\n", word);
        }

        // Recursive call to check the next word
        checkSpellingRecursive(file, dictionary, dictSize);
    }
}