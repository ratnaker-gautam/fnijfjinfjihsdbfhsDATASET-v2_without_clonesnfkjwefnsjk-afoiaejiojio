//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define DICTIONARY_SIZE 50

// Alien Language Dictionary Structure
typedef struct {
    char *earthWord;
    char *alienWord;
} DictionaryEntry;

// Initialize the dictionary with earth to alien translations
DictionaryEntry dictionary[DICTIONARY_SIZE];

// Function prototypes
void initDictionary();
char* translateToAlien(const char *earthWord);
void promptUserForTranslation();
void printDictionary();

int main() {
    printf("Welcome to the Alien Language Translator! 👽🌌\n");
  
    // Step 1: Initialize the dictionary
    initDictionary();
  
    // Step 2: Prompt user for translation
    promptUserForTranslation();

    // Optional: print the entire dictionary
    printf("Would you like to see the entire dictionary? (y/n): ");
    char response;
    scanf(" %c", &response);
    if (response == 'y' || response == 'Y') {
        printDictionary();
    }

    printf("Thank you for using the Alien Language Translator! 🚀👾\n");
    return 0;
}

// Function to initialize the dictionary with translations
void initDictionary() {
    dictionary[0] = (DictionaryEntry){"hello", "zorlax"};
    dictionary[1] = (DictionaryEntry){"friend", "glorp"};
    dictionary[2] = (DictionaryEntry){"space", "vulgarian"};
    dictionary[3] = (DictionaryEntry){"computer", "zogbyte"};
    dictionary[4] = (DictionaryEntry){"language", "frabjous"};
    // Add more entries as needed
    for (int i = 5; i < DICTIONARY_SIZE; i++) {
        dictionary[i] = (DictionaryEntry){NULL, NULL};  // Initialize empty entries
    }
}

// Function to translate an earth word to alien
char* translateToAlien(const char *earthWord) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (dictionary[i].earthWord != NULL && strcmp(dictionary[i].earthWord, earthWord) == 0) {
            return dictionary[i].alienWord;  // Return the translated word
        }
    }
    return "Unknown";  // Return 'Unknown' if not found
}

// Function to prompt user for translation
void promptUserForTranslation() {
    char earthWord[MAX_LENGTH];
    while (1) {
        printf("\nEnter a word to translate to alien language (or type 'exit' to quit): ");
        scanf("%s", earthWord);

        if (strcmp(earthWord, "exit") == 0) {
            break;  // Exit the loop if user types 'exit'
        }

        char *alienTranslation = translateToAlien(earthWord);
        printf("Alien translation for '%s' is: %s\n", earthWord, alienTranslation);
    }
}

// Function to print the entire dictionary
void printDictionary() {
    printf("Earth to Alien Language Dictionary:\n");
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (dictionary[i].earthWord != NULL) {
            printf("'%s' -> '%s'\n", dictionary[i].earthWord, dictionary[i].alienWord);
        }
    }
}