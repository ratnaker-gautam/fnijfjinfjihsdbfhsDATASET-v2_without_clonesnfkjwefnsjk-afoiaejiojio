//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function prototypes
void convertToLower(char *str);
int isWordInDictionary(const char *word, const char *dictionary[], int dictionarySize);
void checkSpelling(const char *input, const char *dictionary[], int dictionarySize);

int main() {
    // Initialize a simple dictionary
    const char *dictionary[] = {
        "mathematics", "is", "the", "science", "of",
        "numbers", "shapes", "and", "patterns", "operation",
        "addition", "subtraction", "multiplication", "division",
        "algebra", "geometry", "calculus", "trigonometry"
    };
    int dictionarySize = sizeof(dictionary) / sizeof(dictionary[0]);

    // Input string
    char input[MAX_WORD_LENGTH * MAX_WORDS];

    printf("Enter a sentence for spell checking (max %d characters):\n", MAX_WORD_LENGTH * MAX_WORDS - 1);
    fgets(input, sizeof(input), stdin);

    // Check spelling
    checkSpelling(input, dictionary, dictionarySize);

    return 0;
}

// Function to convert string to lowercase
void convertToLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, const char *dictionary[], int dictionarySize) {
    for (int i = 0; i < dictionarySize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to check spelling in a given input
void checkSpelling(const char *input, const char *dictionary[], int dictionarySize) {
    char tempWord[MAX_WORD_LENGTH];
    int wordIndex = 0;
    int wordsChecked = 0;

    printf("\nChecking spelling...\n");

    for (int i = 0; input[i] != '\0'; i++) {
        // If the character is a letter, accumulate it in tempWord
        if (isalpha(input[i])) {
            tempWord[wordIndex++] = input[i];
        } else {
            // If a word has been built
            if (wordIndex > 0) {
                tempWord[wordIndex] = '\0'; // Terminate the word
                convertToLower(tempWord); // Convert word to lowercase

                // Check if the word exists in the dictionary
                if (!isWordInDictionary(tempWord, dictionary, dictionarySize)) {
                    printf("Misspelled word: %s\n", tempWord);
                }
                wordsChecked++;
                wordIndex = 0; // Reset for next word
            }
        }
    }

    // Check for the last word if input does not end with a delimiter
    if (wordIndex > 0) {
        tempWord[wordIndex] = '\0';
        convertToLower(tempWord);
        if (!isWordInDictionary(tempWord, dictionary, dictionarySize)) {
            printf("Misspelled word: %s\n", tempWord);
        }
        wordsChecked++;
    }

    // Summary of words checked
    printf("\nTotal words checked: %d\n", wordsChecked);
}