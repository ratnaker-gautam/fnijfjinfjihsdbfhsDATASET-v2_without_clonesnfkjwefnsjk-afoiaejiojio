//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024
#define DICTIONARY_SIZE 10000
#define NOT_FOUND -1

// Function to convert a word to lowercase
void toLowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to load the dictionary into an array
int loadDictionary(char dictionary[][MAX_WORD_LENGTH], const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        return 0;
    }
    
    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < DICTIONARY_SIZE) {
        dictionary[count][strcspn(dictionary[count], "\n")] = 0; // Remove newline character
        count++;
    }
    
    fclose(file);
    return count;
}

// Function to check if a word exists in the dictionary
int isWordInDictionary(char dictionary[][MAX_WORD_LENGTH], int dictSize, const char *word) {
    for (int i = 0; i < dictSize; i++) {
        if (strcasecmp(dictionary[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to read a file and check for spelling errors
void spellCheck(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;
    
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        lineNumber++;
        char *word = strtok(line, " ,.!?\"'\n");
        
        while (word != NULL) {
            char lowercaseWord[MAX_WORD_LENGTH];
            strcpy(lowercaseWord, word);
            toLowercase(lowercaseWord);
            
            if (isWordInDictionary(dictionary, dictSize, lowercaseWord) == 0) {
                printf("Misspelled word '%s' found on line %d.\n", word, lineNumber);
            }
            word = strtok(NULL, " ,.!?\"'\n");
        }
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictSize = loadDictionary(dictionary, argv[1]);
    
    if (dictSize == 0) {
        fprintf(stderr, "No words loaded from the dictionary.\n");
        return EXIT_FAILURE;
    }
    
    spellCheck(argv[2], dictionary, dictSize);
    
    return EXIT_SUCCESS;
}