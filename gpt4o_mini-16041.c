//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

// Function Declarations
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *wordCount);
int isWordInDictionary(char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount);
void suggestCorrections(char *misspelled, char dictionary[][MAX_WORD_LENGTH], int wordCount);
void toLowerCase(char *str);

int main() {
    char dictionary[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount = 0;
    
    // Load dictionary
    loadDictionary("dictionary.txt", dictionary, &wordCount);
    
    // Input the text to be spell checked
    printf("Enter a sentence to check for spelling errors:\n");
    char input[1000]; // assuming input will not exceed 1000 characters
    fgets(input, sizeof(input), stdin);
    
    // Tokenize the input and check each word
    char *token = strtok(input, " \n");
    while (token != NULL) {
        char word[MAX_WORD_LENGTH];
        strncpy(word, token, MAX_WORD_LENGTH);
        toLowerCase(word);
        
        // If the word is not in the dictionary
        if (!isWordInDictionary(word, dictionary, wordCount)) {
            printf("Misspelled word: %s\n", token);
            suggestCorrections(word, dictionary, wordCount);
        }
        token = strtok(NULL, " \n");
    }
    
    return 0;
}

// Load dictionary from a file
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open dictionary file %s.\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*wordCount], MAX_WORD_LENGTH, file) && *wordCount < MAX_WORDS) {
        // Remove newline character
        dictionary[*wordCount][strcspn(dictionary[*wordCount], "\n")] = '\0';
        (*wordCount)++;
    }

    fclose(file);
}

// Check if a word is in the dictionary
int isWordInDictionary(char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // word found
        }
    }
    return 0; // word not found
}

// Suggest corrections for a misspelled word
void suggestCorrections(char *misspelled, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    printf("Possible corrections:\n");
    for (int i = 0; i < wordCount; i++) {
        // Check if the words have similar length and a maximum edit distance of 1
        if (abs((int)strlen(misspelled) - (int)strlen(dictionary[i])) <= 1) {
            int diffCount = 0;
            int len = strlen(misspelled) < strlen(dictionary[i]) ? strlen(misspelled) : strlen(dictionary[i]);
            
            // Count character differences
            for (int j = 0; j < len; j++) {
                if (misspelled[j] != dictionary[i][j]) {
                    diffCount++;
                }
            }
            if (diffCount <= 1) {
                printf(" - %s\n", dictionary[i]);
            }
        }
    }
}

// Convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}