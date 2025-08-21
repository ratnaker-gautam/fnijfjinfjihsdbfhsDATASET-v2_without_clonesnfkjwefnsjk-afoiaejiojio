//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Structure to hold a dictionary word
typedef struct {
    char word[MAX_WORD_LENGTH];
} DictionaryWord;

// Function prototypes
void loadDictionary(DictionaryWord *dict, const char *filename, int *wordCount);
int checkSpelling(const char *word, DictionaryWord *dict, int wordCount);
void toLowerCase(char *str);
void displaySuggestions(const char *word, DictionaryWord *dict, int wordCount);
int editDistance(const char *s1, const char *s2);

int main() {
    DictionaryWord dictionary[DICTIONARY_SIZE];
    int wordCount = 0;
    char inputWord[MAX_WORD_LENGTH];

    // Load the dictionary
    loadDictionary(dictionary, "dictionary.txt", &wordCount);

    printf("Welcome to the Spell Checker!\n");
    printf("Enter words to check their spelling (type 'exit' to quit):\n");

    while (1) {
        printf("Word: ");
        scanf("%s", inputWord);
        
        // Exit if user types 'exit'
        if (strcmp(inputWord, "exit") == 0) {
            break;
        }

        // Check spelling
        toLowerCase(inputWord);
        if (checkSpelling(inputWord, dictionary, wordCount)) {
            printf("'%s' is spelled correctly.\n", inputWord);
        } else {
            printf("'%s' is misspelled.\n", inputWord);
            displaySuggestions(inputWord, dictionary, wordCount);
        }
    }

    printf("Thank you for using the Spell Checker!\n");
    return 0;
}

// Load dictionary from a file
void loadDictionary(DictionaryWord *dict, const char *filename, int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening dictionary file.\n");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fgets(word, sizeof(word), file) != NULL && *wordCount < DICTIONARY_SIZE) {
        // Remove newline character
        word[strcspn(word, "\n")] = '\0';
        strcpy(dict[*wordCount].word, word);
        (*wordCount)++;
    }

    fclose(file);
}

// Check if the word is in the dictionary
int checkSpelling(const char *word, DictionaryWord *dict, int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dict[i].word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Convert a string to lower case
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Display suggestions for a misspelled word
void displaySuggestions(const char *word, DictionaryWord *dict, int wordCount) {
    printf("Did you mean:\n");
    for (int i = 0; i < wordCount; i++) {
        if (editDistance(word, dict[i].word) == 1) {
            printf("- %s\n", dict[i].word);
        }
    }
}

// Calculate the edit distance between two strings
int editDistance(const char *s1, const char *s2) {
    int len1 = strlen(s1);
    int len2 = strlen(s2);
    int distance = 0;

    // Count the number of different characters (only for the same length)
    if (len1 == len2) {
        for (int i = 0; i < len1; i++) {
            if (s1[i] != s2[i]) {
                distance++;
            }
        }
        return distance;
    }

    // Return a large distance for differing lengths
    return len1 > len2 ? len1 - len2 + 1 : len2 - len1 + 1;
}