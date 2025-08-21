//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function prototypes
void loadDictionary(char words[][MAX_WORD_LENGTH], int *wordCount);
int isWordInDictionary(const char *word, char words[][MAX_WORD_LENGTH], int wordCount);
void checkSpelling(const char *text, char words[][MAX_WORD_LENGTH], int wordCount);
void suggestCorrections(const char *wrongWord, char words[][MAX_WORD_LENGTH], int wordCount);

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount = 0;
    char inputText[1000];

    // Load the dictionary from a file
    loadDictionary(dictionary, &wordCount);

    // Get input text from the user
    printf("Enter text to check for spelling (EOF to end input):\n");
    while (fgets(inputText, sizeof(inputText), stdin)) {
        checkSpelling(inputText, dictionary, wordCount);
        printf("Enter more text (EOF to stop):\n");
    }

    return 0;
}

// Function to load dictionary words from a file
void loadDictionary(char words[][MAX_WORD_LENGTH], int *wordCount) {
    FILE *dictFile = fopen("dictionary.txt", "r");
    if (!dictFile) {
        fprintf(stderr, "Could not open dictionary file.\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(words[*wordCount], MAX_WORD_LENGTH, dictFile)) {
        // Remove new line character at the end
        words[*wordCount][strcspn(words[*wordCount], "\n")] = 0;
        (*wordCount)++;
    }

    fclose(dictFile);
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, char words[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcasecmp(word, words[i]) == 0) { // case insensitive comparison
            return 1;
        }
    }
    return 0;
}

// Function to check spelling of the input text
void checkSpelling(const char *text, char words[][MAX_WORD_LENGTH], int wordCount) {
    char word[MAX_WORD_LENGTH];
    const char *t = text;
    int i = 0;

    while (*t) {
        // Skip non-alphabet characters
        if ((*t >= 'a' && *t <= 'z') || (*t >= 'A' && *t <= 'Z')) {
            word[i++] = *t;
            t++;
        } else {
            if (i > 0) {
                word[i] = '\0'; // terminate the word
                if (!isWordInDictionary(word, words, wordCount)) {
                    printf("Misspelled word: %s\n", word);
                    suggestCorrections(word, words, wordCount);
                }
                i = 0; // reset index for next word
            }
            t++;
        }
    }
}

// Function to suggest corrections for misspelled words
void suggestCorrections(const char *wrongWord, char words[][MAX_WORD_LENGTH], int wordCount) {
    printf("Suggestions for '%s':\n", wrongWord);
    for (int i = 0; i < wordCount; i++) {
        if (abs((int)strlen(wrongWord) - (int)strlen(words[i])) <= 1) {
            if (strncmp(wrongWord, words[i], strlen(wrongWord) - 1) == 0 ||
                strncmp(wrongWord + 1, words[i], strlen(wrongWord) - 1) == 0) {
                printf("- %s\n", words[i]);
            }
        }
    }
}