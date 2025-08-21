//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_WORDS 10000

// Function prototypes
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]);
int checkSpelling(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictionarySize);
void toLowerCase(char *word);

int main() {
    char dictionary[MAX_DICTIONARY_WORDS][MAX_WORD_LENGTH];
    int dictionarySize;

    // Load the dictionary words from the file
    dictionarySize = loadDictionary("dictionary.txt", dictionary);
    if (dictionarySize < 0) {
        fprintf(stderr, "Error loading dictionary.\n");
        return 1;
    }

    char input[MAX_WORD_LENGTH];
    printf("Enter a sentence (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *word = strtok(input, " ");
        int misspelledCount = 0;

        printf("Misspelled words: ");
        while (word != NULL) {
            toLowerCase(word);
            if (checkSpelling(word, dictionary, dictionarySize) == 0) {
                printf("%s ", word);
                misspelledCount++;
            }
            word = strtok(NULL, " ");
        }

        if (misspelledCount == 0) {
            printf("None\n");
        } else {
            printf("\nTotal misspelled words: %d\n", misspelledCount);
        }
    }

    return 0;
}

// Load the dictionary from a file into a 2D array
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open dictionary file");
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL && count < MAX_DICTIONARY_WORDS) {
        // Remove newline character at the end of the word
        dictionary[count][strcspn(dictionary[count], "\n")] = 0;
        count++;
    }

    fclose(file);
    return count;
}

// Check if a word is in the dictionary
int checkSpelling(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictionarySize) {
    for (int i = 0; i < dictionarySize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Convert a word to lowercase
void toLowerCase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}