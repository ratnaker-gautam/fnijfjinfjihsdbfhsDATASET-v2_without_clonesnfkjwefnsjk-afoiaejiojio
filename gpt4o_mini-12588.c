//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to convert a string to lowercase
void toLowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to load a dictionary file into memory
int loadDictionary(const char* filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open dictionary file.\n");
        return -1;
    }

    int wordCount = 0;
    while (fgets(dictionary[wordCount], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character if present
        dictionary[wordCount][strcspn(dictionary[wordCount], "\n")] = '\0';
        toLowerCase(dictionary[wordCount]);
        wordCount++;
        if (wordCount >= DICTIONARY_SIZE) {
            break; // Avoid exceeding the array limits
        }
    }

    fclose(file);
    return wordCount;
}

// Function to check if a word is in the dictionary
int checkWord(const char* word, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to get a word from the input text
int getNextWord(char* word, FILE* file) {
    int c, i = 0;
    while ((c = fgetc(file)) != EOF) {
        if (isalpha(c) || c == '\'') {
            word[i++] = c;
        } else if (i > 0) {
            word[i] = '\0';
            return 1; // Return if a word was formed
        }
    }
    return (i > 0) ? 1 : 0; // Return the last word if any
}

// Main spell checking function
void spellCheck(const char* textFilename, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    FILE* file = fopen(textFilename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open text file.\n");
        return;
    }

    char word[MAX_WORD_LENGTH];
    int misspelledCount = 0;

    printf("Misspelled words:\n");
    while (getNextWord(word, file)) {
        toLowerCase(word);
        if (!checkWord(word, dictionary, wordCount)) {
            printf("%s\n", word);
            misspelledCount++;
        }
    }

    fclose(file);
    if (misspelledCount == 0) {
        printf("No misspelled words found.\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount = loadDictionary(argv[1], dictionary);
    if (wordCount < 0) {
        return EXIT_FAILURE;
    }

    spellCheck(argv[2], dictionary, wordCount);
    return EXIT_SUCCESS;
}