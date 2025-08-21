//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024
#define MAX_DICTIONARY_SIZE 10000

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictionarySize) {
    for (int i = 0; i < dictionarySize; i++) {
        if (strcmp(dictionary[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to load the dictionary into memory
int loadDictionary(char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file %s\n", filename);
        return -1;
    }
    
    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL) {
        size_t len = strlen(dictionary[count]);
        if (len > 0 && dictionary[count][len-1] == '\n') {
            dictionary[count][len-1] = '\0'; // Remove newline
        }
        count++;
        if (count >= MAX_DICTIONARY_SIZE) {
            break; // Prevent overflow
        }
    }
    
    fclose(file);
    return count; // Return number of words read
}

// Function to check spelling in a text file
void checkSpelling(char *textFilename, char dictionary[][MAX_WORD_LENGTH], int dictionarySize) {
    FILE *file = fopen(textFilename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open text file %s\n", textFilename);
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        // Tokenize the line into words
        char *token = strtok(line, " ,.!?\"\n");
        while (token) {
            char word[MAX_WORD_LENGTH];
            strncpy(word, token, MAX_WORD_LENGTH);
            word[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
            toLowerCase(word); // Convert to lowercase
            
            // Check if the word is in the dictionary
            if (!isWordInDictionary(word, dictionary, dictionarySize)) {
                printf("Misspelled word: %s\n", word);
            }
            token = strtok(NULL, " ,.!?\"\n");
        }
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictionarySize = loadDictionary(argv[1], dictionary);
    if (dictionarySize < 0) {
        return EXIT_FAILURE; // Exit if dictionary couldn't be loaded
    }
    
    checkSpelling(argv[2], dictionary, dictionarySize);
    
    return EXIT_SUCCESS;
}