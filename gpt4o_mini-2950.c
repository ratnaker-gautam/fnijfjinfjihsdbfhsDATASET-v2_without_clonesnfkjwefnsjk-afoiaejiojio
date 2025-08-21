//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to load the dictionary into an array
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open dictionary file.\n");
        return 0;
    }

    int index = 0;
    while (fgets(dictionary[index], MAX_WORD_LENGTH, file)) {
        // Remove newline character
        dictionary[index][strcspn(dictionary[index], "\n")] = 0;
        toLowerCase(dictionary[index]);
        index++;
        if (index >= MAX_DICTIONARY_SIZE) {
            break; // Prevent overflow
        }
    }
    fclose(file);
    return index; // Return the size of the dictionary
}

// Function to check if a word is in the dictionary
int checkWord(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to get user input and check spelling
void checkSpelling(char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    char word[MAX_WORD_LENGTH];
    
    printf("Enter words to check spelling (type 'exit' to quit):\n");
    while (1) {
        printf("> ");
        scanf("%s", word);

        // Convert to lowercase for comparison
        toLowerCase(word);

        if (strcmp(word, "exit") == 0) {
            break; // Exit condition
        }

        if (checkWord(word, dictionary, dictSize)) {
            printf("'%s' is spelled correctly.\n", word);
        } else {
            printf("'%s' is misspelled.\n", word);
        }
    }
}

int main() {
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictSize = loadDictionary("dictionary.txt", dictionary);

    if (dictSize > 0) {
        checkSpelling(dictionary, dictSize);
    } else {
        printf("Dictionary is empty or could not be loaded.\n");
    }

    return 0;
}