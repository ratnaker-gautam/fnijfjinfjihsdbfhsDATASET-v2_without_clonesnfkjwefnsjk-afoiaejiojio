//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

void loadDictionary(char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int *wordCount) {
    FILE *file = fopen("dictionary.txt", "r");
    if (!file) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*wordCount], MAX_WORD_LENGTH, file) != NULL && *wordCount < DICTIONARY_SIZE) {
        // Remove newline character, if present
        dictionary[*wordCount][strcspn(dictionary[*wordCount], "\n")] = '\0';
        (*wordCount)++;
    }
    
    fclose(file);
}

int isWordInDictionary(const char *word, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return 1; // Found the word
        }
    }
    return 0; // Not found
}

void checkSpelling(const char *textFile, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int wordCount) {
    FILE *file = fopen(textFile, "r");
    if (!file) {
        perror("Could not open text file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        // Remove punctuation from the word
        char cleanedWord[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; word[i]; i++) {
            if (isalpha(word[i])) {
                cleanedWord[j++] = tolower(word[i]); // Convert to lowercase and copy
            }
        }
        cleanedWord[j] = '\0'; // Null-terminate
        
        if (!isWordInDictionary(cleanedWord, dictionary, wordCount)) {
            printf("Misspelled word: %s\n", cleanedWord);
        }
    }

    fclose(file);
}

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount = 0;

    // Load the dictionary
    loadDictionary(dictionary, &wordCount);
    printf("Loaded %d words from dictionary.\n\n", wordCount);

    // Check spelling of words in given text file
    const char *textFile = "text.txt"; // File to check
    printf("Checking spelling in file: %s\n", textFile);
    checkSpelling(textFile, dictionary, wordCount);

    return 0;
}