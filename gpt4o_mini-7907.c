//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000
#define MAX_TEXT_LENGTH 1000

// Function prototypes
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *wordCount);
int isCorrectlySpelled(const char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount);
void checkSpelling(const char *text, char dictionary[][MAX_WORD_LENGTH], int wordCount);
void toLowerCase(char *word);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount = 0;

    // Load dictionary from the specified file
    loadDictionary(argv[1], dictionary, &wordCount);

    // Open the text file
    FILE *textFile = fopen(argv[2], "r");
    if (textFile == NULL) {
        perror("Error opening text file");
        return EXIT_FAILURE;
    }

    // Read the entire text from the file
    char text[MAX_TEXT_LENGTH];
    fread(text, sizeof(char), MAX_TEXT_LENGTH, textFile);
    fclose(textFile);

    // Check the spelling of words in the loaded text
    checkSpelling(text, dictionary, wordCount);

    return EXIT_SUCCESS;
}

// Load dictionary words from a file
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *wordCount) {
    FILE *dictFile = fopen(filename, "r");
    if (dictFile == NULL) {
        perror("Error opening dictionary file");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*wordCount], MAX_WORD_LENGTH, dictFile)) {
        // Remove trailing newline character
        dictionary[*wordCount][strcspn(dictionary[*wordCount], "\n")] = '\0';
        (*wordCount)++;
    }
    fclose(dictFile);
}

// Check if the given word is spelled correctly
int isCorrectlySpelled(const char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;  // Correctly spelled
        }
    }
    return 0;  // Misspelled
}

// Check spelling of words in the text
void checkSpelling(const char *text, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    char word[MAX_WORD_LENGTH];
    int index = 0;

    for (int i = 0; i <= strlen(text); i++) {
        // Check for word boundaries
        if (text[i] == ' ' || text[i] == '\n' || text[i] == '\0' || ispunct(text[i])) {
            if (index > 0) {
                word[index] = '\0'; // Null-terminate the current word
                toLowerCase(word);
                if (!isCorrectlySpelled(word, dictionary, wordCount)) {
                    printf("Misspelled word: %s\n", word);
                }
                index = 0; // Reset index for the next word
            }
        } else {
            if (index < MAX_WORD_LENGTH - 1) {
                word[index] = text[i]; // Add character to word
                index++;
            }
        }
    }
}

// Convert a word to lowercase to make checking case-insensitive
void toLowerCase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char)word[i]);
    }
}