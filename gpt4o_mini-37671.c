//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICT_WORDS 1000
#define MAX_TEXT_LENGTH 10000

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to compare two strings ignoring case
int compareStringsIgnoreCase(const char *str1, const char *str2) {
    return strcasecmp(str1, str2);
}

// Function to load dictionary words from a file
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        return 0;
    }
    
    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < MAX_DICT_WORDS) {
        dictionary[count][strcspn(dictionary[count], "\n")] = 0; // Remove newline
        count++;
    }
    
    fclose(file);
    return count;
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (compareStringsIgnoreCase(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to parse the input text and check for spelling errors
void checkSpelling(const char *text, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    char word[MAX_WORD_LENGTH];
    int position = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            word[position++] = text[i];
        } else {
            if (position > 0) {
                word[position] = '\0';
                if (!isWordInDictionary(word, dictionary, dictSize)) {
                    printf("Misspelled word: %s\n", word);
                }
                position = 0; // Reset for next word
            }
        }
    }
    
    // Check for the last word if it ends without punctuation
    if (position > 0) {
        word[position] = '\0';
        if (!isWordInDictionary(word, dictionary, dictSize)) {
            printf("Misspelled word: %s\n", word);
        }
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[MAX_DICT_WORDS][MAX_WORD_LENGTH];
    int dictSize = loadDictionary(argv[1], dictionary);
    
    if (dictSize == 0) {
        return EXIT_FAILURE;
    }

    FILE *textFile = fopen(argv[2], "r");
    if (!textFile) {
        perror("Could not open text file");
        return EXIT_FAILURE;
    }

    char text[MAX_TEXT_LENGTH];
    fread(text, sizeof(char), MAX_TEXT_LENGTH - 1, textFile);
    text[MAX_TEXT_LENGTH - 1] = '\0'; // Ensure null-termination

    fclose(textFile);

    printf("Checking spelling...\n");
    checkSpelling(text, dictionary, dictSize);
    
    return EXIT_SUCCESS;
}