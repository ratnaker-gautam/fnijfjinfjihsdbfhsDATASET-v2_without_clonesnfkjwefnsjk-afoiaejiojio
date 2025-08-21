//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function prototypes
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]);
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize);
void toLowerCase(char *word);
void cleanWord(char *word);

// Main function
int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int dictSize;

    // Load the dictionary
    dictSize = loadDictionary("dictionary.txt", dictionary);
    if (dictSize == -1) {
        fprintf(stderr, "Failed to load dictionary.\n");
        return 1;
    }

    printf("Spell Checker Ready! Type 'exit' to quit.\n");
    while (1) {
        printf("Enter a word: ");
        scanf("%s", word);
        
        // Check for exit command
        if (strcmp(word, "exit") == 0) {
            break;
        }
        
        // Clean and convert the word
        cleanWord(word);
        toLowerCase(word);
        
        // Check spelling
        if (isWordInDictionary(word, dictionary, dictSize)) {
            printf("'%s' is spelled correctly.\n", word);
        } else {
            printf("'%s' may be misspelled!\n", word);
        }
    }

    return 0;
}

// Load the dictionary from a file
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1; // Error opening file
    }
    
    int count = 0;
    while (fscanf(file, "%99s", dictionary[count]) == 1 && count < DICTIONARY_SIZE) {
        count++;
    }
    fclose(file);
    
    return count; // Return the number of words loaded
}

// Check if the word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Found word
        }
    }
    return 0; // Word not found
}

// Convert word to lowercase
void toLowerCase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char)word[i]);
    }
}

// Clean the word by removing punctuation
void cleanWord(char *word) {
    char temp[MAX_WORD_LENGTH];
    int j = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        if (isalnum((unsigned char)word[i])) {
            temp[j++] = word[i];
        }
    }
    temp[j] = '\0'; // Null terminate the cleaned word
    strcpy(word, temp); // Copy it back to the original
}