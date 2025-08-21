//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICT_SIZE 10000
#define BUFFER_SIZE 1024

// Function prototypes
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *dictCount);
void normalizeString(char *str);
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictCount);
void suggestCorrections(const char *misspelledWord, char dictionary[][MAX_WORD_LENGTH], int dictCount);

// Main function
int main() {
    char dictionary[DICT_SIZE][MAX_WORD_LENGTH];
    int dictCount = 0;

    // Load the dictionary from file
    loadDictionary("dictionary.txt", dictionary, &dictCount);
    
    char input[BUFFER_SIZE];
    printf("Enter a sentence to check for spelling errors:\n");
    fgets(input, sizeof(input), stdin);
    
    // Normalize the input string to make it easier for checking words
    normalizeString(input);
    
    // Tokenize the input string and check each word
    char *token = strtok(input, " ");
    while (token != NULL) {
        if (!isWordInDictionary(token, dictionary, dictCount)) {
            printf("Misspelled word: '%s'\n", token);
            suggestCorrections(token, dictionary, dictCount);
        }
        token = strtok(NULL, " ");
    }

    return 0;
}

// Function to load the dictionary
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *dictCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*dictCount], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character
        dictionary[*dictCount][strcspn(dictionary[*dictCount], "\n")] = 0;
        (*dictCount)++;
        if (*dictCount >= DICT_SIZE) break; // Avoid overflow
    }
    
    fclose(file);
    printf("Loaded %d words from the dictionary.\n", *dictCount);
}

// Function to normalize string: convert to lowercase and remove punctuation
void normalizeString(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
        if (ispunct(str[i]) && str[i] != '\'') { // Allow apostrophe for contractions
            str[i] = ' ';
        }
    }
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictCount) {
    for (int i = 0; i < dictCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to suggest corrections for misspelled words
void suggestCorrections(const char *misspelledWord, char dictionary[][MAX_WORD_LENGTH], int dictCount) {
    printf("Did you mean:\n");

    for (int i = 0; i < dictCount; i++) {
        if (strlen(dictionary[i]) == strlen(misspelledWord)) {
            int diffCount = 0;
            for (int j = 0; j < strlen(misspelledWord); j++) {
                if (misspelledWord[j] != dictionary[i][j]) {
                    diffCount++;
                }
            }
            if (diffCount == 1) { // Suggest words with one character difference
                printf("  - %s\n", dictionary[i]);
            }
        }
    }
}