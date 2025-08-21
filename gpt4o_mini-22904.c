//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 1000

// Function to load dictionary words from a file
int loadDictionary(const char* filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening dictionary file\n");
        return -1;
    }

    int wordCount = 0;
    while (fgets(dictionary[wordCount], MAX_WORD_LENGTH, file) != NULL && wordCount < MAX_DICTIONARY_SIZE) {
        // Remove newline character from the end
        dictionary[wordCount][strcspn(dictionary[wordCount], "\n")] = '\0';
        wordCount++;
    }

    fclose(file);
    return wordCount;
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char* word, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to suggest similar words based on single character replacement
void suggestSimilarWords(const char* word, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    printf("Did you mean:\n");
    for (int i = 0; i < wordCount; i++) {
        if (strlen(dictionary[i]) == strlen(word)) {
            int differences = 0;
            for (int j = 0; j < strlen(word); j++) {
                if (word[j] != dictionary[i][j]) {
                    differences++;
                }
            }
            if (differences == 1) {
                printf("- %s\n", dictionary[i]);
            }
        }
    }
}

// Main function
int main() {
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount = loadDictionary("dictionary.txt", dictionary);
    
    if (wordCount < 0) {
        return 1;
    }

    char inputWord[MAX_WORD_LENGTH];
    printf("Enter a word to check (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(inputWord, MAX_WORD_LENGTH, stdin);
        inputWord[strcspn(inputWord, "\n")] = '\0'; // Remove the newline character
        
        if (strcmp(inputWord, "exit") == 0) {
            break;
        }

        if (isWordInDictionary(inputWord, dictionary, wordCount)) {
            printf("Correct spelling: %s\n", inputWord);
        } else {
            printf("Incorrect spelling: %s\n", inputWord);
            suggestSimilarWords(inputWord, dictionary, wordCount);
        }
    }

    return 0;
}