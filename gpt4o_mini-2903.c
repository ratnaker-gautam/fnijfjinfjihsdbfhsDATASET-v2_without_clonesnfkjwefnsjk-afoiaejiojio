//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

 // Structure to hold dictionary words
typedef struct {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount;
} Dictionary;

// Function to convert a string to lowercase
void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to load dictionary from a file
Dictionary loadDictionary(const char *filename) {
    Dictionary dict;
    dict.wordCount = 0;
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(dict.words[dict.wordCount], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character
        dict.words[dict.wordCount][strcspn(dict.words[dict.wordCount], "\n")] = 0;
        toLower(dict.words[dict.wordCount]);  // Convert to lowercase
        dict.wordCount++;
    }
    
    fclose(file);
    return dict;
}

// Function to check if a word exists in the dictionary
int checkWord(const Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->wordCount; i++) {
        if (strcmp(dict->words[i], word) == 0) {
            return 1;  // Word found
        }
    }
    return 0;  // Word not found
}

// Function to check the text file against the dictionary
void checkSpelling(const Dictionary *dict, const char *textFilename) {
    FILE *file = fopen(textFilename, "r");
    if (file == NULL) {
        perror("Could not open text file");
        exit(EXIT_FAILURE);
    }
    
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        // Remove punctuation from the word
        char cleanWord[MAX_WORD_LENGTH];
        int p = 0;
        for (int i = 0; word[i]; i++) {
            if (isalnum(word[i])) {
                cleanWord[p++] = word[i];
            }
        }
        cleanWord[p] = '\0';  // Null terminate the cleaned word
        toLower(cleanWord);   // Convert to lowercase
        
        // Check the cleaned word against the dictionary
        if (!checkWord(dict, cleanWord)) {
            printf("Misspelled word: %s\n", cleanWord);
        }
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    // Load dictionary
    Dictionary dict = loadDictionary(argv[1]);
    
    // Check spelling in the given text file
    checkSpelling(&dict, argv[2]);
    
    return EXIT_SUCCESS;
}