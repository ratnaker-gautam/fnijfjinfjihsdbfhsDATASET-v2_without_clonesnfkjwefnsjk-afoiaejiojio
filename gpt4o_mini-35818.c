//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000

// Function prototypes
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]);
void toLowerCase(char *str);
int isInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int size);
void suggestCorrections(const char *incorrectWord, char dictionary[][MAX_WORD_LENGTH], int size);

// Main function
int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    char input[MAX_WORD_LENGTH];
    int dictSize;

    // Load the dictionary
    dictSize = loadDictionary("dictionary.txt", dictionary);
    if (dictSize == -1) {
        printf("Error loading dictionary.\n");
        return 1;
    }

    printf("Enter words to check (type 'exit' to quit):\n");

    while (1) {
        printf("Word: ");
        scanf("%s", input);
        toLowerCase(input);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (!isInDictionary(input, dictionary, dictSize)) {
            printf("The word '%s' is misspelled.\n", input);
            suggestCorrections(input, dictionary, dictSize);
        } else {
            printf("The word '%s' is correctly spelled.\n", input);
        }
    }

    return 0;
}

// Function to load the dictionary from a file
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1; // Error opening file
    }

    int index = 0;
    while (fgets(dictionary[index], MAX_WORD_LENGTH, file) != NULL && index < DICTIONARY_SIZE) {
        // Remove newline character
        dictionary[index][strcspn(dictionary[index], "\n")] = 0;
        index++;
    }

    fclose(file);
    return index; // Number of words loaded
}

// Convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Check if the word is in the dictionary
int isInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Suggest possible corrections for the misspelled word
void suggestCorrections(const char *incorrectWord, char dictionary[][MAX_WORD_LENGTH], int size) {
    printf("Suggestions for '%s':\n", incorrectWord);
    for (int i = 0; i < size; i++) {
        if (strlen(dictionary[i]) == strlen(incorrectWord)) {
            int diffCount = 0;
            for (int j = 0; j < strlen(incorrectWord); j++) {
                if (incorrectWord[j] != dictionary[i][j]) {
                    diffCount++;
                }
            }
            if (diffCount == 1) {
                printf("- %s\n", dictionary[i]);
            }
        }
    }
}