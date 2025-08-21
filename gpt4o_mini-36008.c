//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to load the dictionary into an array
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Alas, the dictionary could not be found. A love unfulfilled...\n");
        return 0;
    }
    
    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < DICTIONARY_SIZE) {
        dictionary[count][strcspn(dictionary[count], "\n")] = 0; // Remove newline
        count++;
    }
    
    fclose(file);
    return count;
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word is found
        }
    }
    return 0; // Word not found
}

// Function to check a love letter for spelling mistakes
void checkLoveLetter(char *letter, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    char *token = strtok(letter, " ");
    
    while (token) {
        char word[MAX_WORD_LENGTH];
        strcpy(word, token);
        toLowerCase(word);
        
        if (!isWordInDictionary(word, dictionary, dictSize)) {
            printf("Oh dear heart, the word '%s' is a lost whisper... \n", token);
        }
        
        token = strtok(NULL, " ");
    }
}

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictSize = loadDictionary("dictionary.txt", dictionary);
    
    if (dictSize == 0) {
        return 1; // Failed to load dictionary
    }
    
    printf("Welcome, dear friend, to the love letter spell checker...\n");
    char loveLetter[1000];
    
    printf("Please compose your love letter:\n");
    fgets(loveLetter, sizeof(loveLetter), stdin);
    
    printf("Let me unravel the strings of your heart...\n");
    checkLoveLetter(loveLetter, dictionary, dictSize);
    
    printf("Thank you for trusting me with your feelings. Continue to express love in all its beautiful turmoil!\n");
    return 0;
}