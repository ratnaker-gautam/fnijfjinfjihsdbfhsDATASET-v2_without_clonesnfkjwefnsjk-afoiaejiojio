//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_DICTIONARY_SIZE 10000
#define MAX_INPUT_LENGTH 200
#define TRUE 1
#define FALSE 0

// Function Declarations
void loadDictionary(char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int *wordCount);
int checkWord(const char *word, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int wordCount);
void suggestCorrections(const char *word, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int wordCount);
void toLowerCase(char *str);

int main() {
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount = 0;

    // Load the dictionary
    loadDictionary(dictionary, &wordCount);

    char input[MAX_INPUT_LENGTH];
    printf("Welcome to the C Spell Checker!\n");
    printf("Enter a sentence to check (type 'exit' to quit):\n");

    while (TRUE) {
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove the trailing newline

        // Exit the loop if user types 'exit'
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Tokenize input and check each word
        char *token = strtok(input, " ");
        while (token != NULL) {
            char tempWord[MAX_WORD_LENGTH];
            strcpy(tempWord, token);
            toLowerCase(tempWord);

            // Check if the word is in the dictionary
            if (!checkWord(tempWord, dictionary, wordCount)) {
                printf("Misspelled word: %s\n", token);
                suggestCorrections(tempWord, dictionary, wordCount);
            }

            token = strtok(NULL, " "); // Move to the next word
        }
    }

    printf("Thank you for using the spell checker!\n");
    return 0;
}

// Function to load words from a dictionary file into an array
void loadDictionary(char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int *wordCount) {
    FILE *file = fopen("dictionary.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file.\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*wordCount], MAX_WORD_LENGTH, file)) {
        dictionary[*wordCount][strcspn(dictionary[*wordCount], "\n")] = '\0'; // Remove newline
        (*wordCount)++;
        if (*wordCount >= MAX_DICTIONARY_SIZE) {
            break; // Avoid exceeding the size limit
        }
    }
    fclose(file);
}

// Function to check if a word exists in the dictionary
int checkWord(const char *word, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return TRUE; // Word found
        }
    }
    return FALSE; // Word not found
}

// Function to suggest corrections for a misspelled word
void suggestCorrections(const char *word, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int wordCount) {
    printf("Suggestions: \n");

    // Simple correction logic based on edit distance
    for (int i = 0; i < wordCount; i++) {
        int diffCount = 0;
        for (int j = 0; j < strlen(word) && j < strlen(dictionary[i]); j++) {
            if (word[j] != dictionary[i][j]) {
                diffCount++;
            }
        }
        diffCount += abs(strlen(word) - strlen(dictionary[i]));

        if (diffCount <= 1) { // Suggest if the change is minor
            printf("- %s\n", dictionary[i]);
        }
    }
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}