//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to check if a word exists in the dictionary
int checkWordInDictionary(const char *word, const char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word is found in dictionary
        }
    }
    return 0; // Word not found
}

// Function to load the dictionary from a file
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file!\n");
        return 0;
    }
    
    int wordCount = 0;
    while (fgets(dictionary[wordCount], MAX_WORD_LENGTH, file) && wordCount < DICTIONARY_SIZE) {
        toLowerCase(dictionary[wordCount]); // Convert word to lowercase
        dictionary[wordCount][strcspn(dictionary[wordCount], "\n")] = '\0'; // Remove newline
        wordCount++;
    }
    fclose(file);
    return wordCount;
}

// Function to check spelling in a text file
void checkSpelling(const char *textFile, const char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    FILE *file = fopen(textFile, "r");
    if (!file) {
        fprintf(stderr, "Could not open text file!\n");
        return;
    }

    char buffer[256];
    printf("Let's check the spelling in your file: %s\n", textFile);
    
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " ,.!?;\n");
        while (token != NULL) {
            char word[MAX_WORD_LENGTH];
            strcpy(word, token);
            toLowerCase(word);
            
            if (!checkWordInDictionary(word, dictionary, dictSize)) {
                printf("Oops! The word \"%s\" might be misspelled! 😊\n", word);
            } else {
                printf("The word \"%s\" is great! 👍\n", word);
            }
            token = strtok(NULL, " ,.!?;\n");
        }
    }
    fclose(file);
    printf("Spelling check is complete! Keep up the great work! 🎉\n");
}

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictSize = loadDictionary("dictionary.txt", dictionary);
    
    if (dictSize > 0) {
        checkSpelling("text.txt", dictionary, dictSize);
    } else {
        printf("No words loaded from the dictionary. Please check your dictionary file. 📜\n");
    }

    return 0;
}