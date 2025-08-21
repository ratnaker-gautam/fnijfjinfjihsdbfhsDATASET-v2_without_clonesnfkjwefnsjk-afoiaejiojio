//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char *alien_word;
    char *english_translation;
} AlienLanguageEntry;

// Declare an array of AlienLanguageEntry structs to store the dictionary
AlienLanguageEntry dictionary[] = {
    {"yoba", "hello"},
    {"glop", "goodbye"},
    {"frobnitz", "computer"},
    {"flarp", "alien"},
    {"blaarg", "love"}
};

// Define the number of entries in the dictionary
#define NUM_DICTIONARY_ENTRIES (sizeof(dictionary) / sizeof(AlienLanguageEntry))

// Function to translate an alien word to English
char *alien_to_english(char *alien_word) {
    // Iterate over the dictionary entries
    for (int i = 0; i < NUM_DICTIONARY_ENTRIES; i++) {
        // If the alien word matches an entry in the dictionary,
        // return the English translation
        if (strcmp(alien_word, dictionary[i].alien_word) == 0) {
            return dictionary[i].english_translation;
        }
    }

    // If the alien word is not found in the dictionary,
    // return NULL
    return NULL;
}

// Function to translate an English word to Alien
char *english_to_alien(char *english_word) {
    // Iterate over the dictionary entries
    for (int i = 0; i < NUM_DICTIONARY_ENTRIES; i++) {
        // If the English word matches an entry in the dictionary,
        // return the Alien translation
        if (strcmp(english_word, dictionary[i].english_translation) == 0) {
            return dictionary[i].alien_word;
        }
    }

    // If the English word is not found in the dictionary,
    // return NULL
    return NULL;
}

// Main function
int main() {
    char *alien_word = "yoba";
    char *english_word = "goodbye";

    // Translate the alien word to English
    char *english_translation = alien_to_english(alien_word);
    if (english_translation == NULL) {
        printf("Alien word '%s' not found in dictionary\n", alien_word);
    } else {
        printf("Alien word '%s' translates to '%s' in English\n", alien_word, english_translation);
    }

    // Translate the English word to Alien
    char *alien_translation = english_to_alien(english_word);
    if (alien_translation == NULL) {
        printf("English word '%s' not found in dictionary\n", english_word);
    } else {
        printf("English word '%s' translates to '%s' in Alien\n", english_word, alien_translation);
    }

    return 0;
}