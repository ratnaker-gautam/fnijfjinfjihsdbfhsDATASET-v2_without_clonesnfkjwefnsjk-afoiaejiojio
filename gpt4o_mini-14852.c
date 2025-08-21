//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define DICTIONARY_SIZE 1000

// Function to load a dictionary of words
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LEN]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LEN, file) && count < DICTIONARY_SIZE) {
        // Remove newline character
        dictionary[count][strcspn(dictionary[count], "\n")] = 0;
        count++;
    }

    fclose(file);
    return count;
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LEN], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to get a list of suggestions for a misspelled word
void suggestCorrections(const char *misspelled, char dictionary[][MAX_WORD_LEN], int dictSize) {
    printf("Did you mean:\n");

    // Simple suggestion algorithm: words that start with the same letter
    for (int i = 0; i < dictSize; i++) {
        if (toupper(dictionary[i][0]) == toupper(misspelled[0]) && strlen(dictionary[i]) > strlen(misspelled) - 2 && strlen(dictionary[i]) < strlen(misspelled) + 2) {
            printf(" - %s\n", dictionary[i]);
        }
    }
}

// Function to read input text and check for spelling errors
void checkSpellings(const char *text, char dictionary[][MAX_WORD_LEN], int dictSize) {
    const char delimiter[] = " ,.!?;:\"()'\n";
    char *word;
    char *textCopy = strdup(text); // Duplicate text to tokenize

    word = strtok(textCopy, delimiter);
    while (word != NULL) {
        if (!isWordInDictionary(word, dictionary, dictSize)) {
            printf("Spell Error: '%s'\n", word);
            suggestCorrections(word, dictionary, dictSize);
        }
        word = strtok(NULL, delimiter);
    }

    free(textCopy);
}

// Main function with a quest for spelling accuracy
int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LEN];
    int dictSize = loadDictionary("dictionary.txt", dictionary);
    if (dictSize < 0) {
        return EXIT_FAILURE; // Terminate if dictionary couldn't load
    }

    char text[1000];
    printf("Welcome to the Grand Spell Checker Adventure!\n");
    printf("Enter your text (type 'exit' to finish):\n");

    while (1) {
        printf("> ");
        fgets(text, sizeof(text), stdin);

        if (strcmp(text, "exit\n") == 0) {
            printf("Exiting the Spell Checker: Until we meet again!\n");
            break;
        }

        checkSpellings(text, dictionary, dictSize);
    }

    return EXIT_SUCCESS;
}