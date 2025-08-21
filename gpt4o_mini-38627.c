//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to load dictionary words from a file into an array
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open the dictionary file.\n");
        return 0;
    }
    
    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < DICTIONARY_SIZE) {
        dictionary[count][strcspn(dictionary[count], "\n")] = 0; // Remove newline character
        count++;
    }

    fclose(file);
    return count;
}

// Function to check if the word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcasecmp(dictionary[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to suggest corrections based on a single character edit (insert, delete, replace)
void suggestCorrections(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    printf("Suggestions for '%s':\n", word);
    for (int i = 0; i < dictSize; i++) {
        char *dictWord = dictionary[i];

        // Check for insertions
        for (int j = 0; j <= strlen(dictWord); j++) {
            for (char c = 'a'; c <= 'z'; c++) {
                char suggestion[MAX_WORD_LENGTH];
                strncpy(suggestion, dictWord, j);
                suggestion[j] = c;
                strcpy(suggestion + j + 1, dictWord + j);
                if (strcasecmp(suggestion, word) == 0) {
                    printf("Did you mean '%s'?\n", dictWord);
                    return;
                }
            }
        }
        
        // Check for deletions
        for (int j = 0; j < strlen(dictWord); j++) {
            char suggestion[MAX_WORD_LENGTH];
            strncpy(suggestion, dictWord, j);
            strcpy(suggestion + j, dictWord + j + 1);
            if (strcasecmp(suggestion, word) == 0) {
                printf("Did you mean '%s'?\n", dictWord);
                return;
            }
        }

        // Check for replacements
        for (int j = 0; j < strlen(dictWord); j++) {
            for (char c = 'a'; c <= 'z'; c++) {
                if (dictWord[j] != c) {
                    char suggestion[MAX_WORD_LENGTH];
                    strncpy(suggestion, dictWord, j);
                    suggestion[j] = c;
                    strcpy(suggestion + j + 1, dictWord + j + 1);
                    if (strcasecmp(suggestion, word) == 0) {
                        printf("Did you mean '%s'?\n", dictWord);
                        return;
                    }
                }
            }
        }
    }
    printf("No suggestions found.\n");
}

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictSize = loadDictionary("dictionary.txt", dictionary);
    
    if (dictSize == 0) {
        return 1; // No dictionary loaded, exit
    }

    char word[MAX_WORD_LENGTH];
    printf("Enter a word to check its spelling: ");
    scanf("%s", word);

    if (!isWordInDictionary(word, dictionary, dictSize)) {
        printf("'%s' is not found in the dictionary.\n", word);
        suggestCorrections(word, dictionary, dictSize);
    } else {
        printf("'%s' is spelled correctly.\n", word);
    }

    return 0;
}