//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the alien language lexicon
const char *alien_lexicon[] = {
    "abra", "cadabra", "hocus", "pocus", "alakazam", "open", "sesame", "bibbidi", "bobbidi", "boo"
};

// Define the English language lexicon
const char *english_lexicon[] = {
    "hello", "world", "computer", "science", "programming", "alien", "language", "translator", "magic", "spell"
};

// Function to translate a word from alien language to English
char *alien_to_english(const char *alien_word) {
    for (int i = 0; i < sizeof(alien_lexicon) / sizeof(const char *); i++) {
        if (strcmp(alien_word, alien_lexicon[i]) == 0) {
            return strdup(english_lexicon[i]);
        }
    }

    return NULL;
}

// Function to translate a word from English to alien language
char *english_to_alien(const char *english_word) {
    for (int i = 0; i < sizeof(english_lexicon) / sizeof(const char *); i++) {
        if (strcmp(english_word, english_lexicon[i]) == 0) {
            return strdup(alien_lexicon[i]);
        }
    }

    return NULL;
}

// Function to test the alien language translator
void test_alien_language_translator() {
    printf("Testing the alien language translator...\n");

    // Test alien to English translation
    char *alien_word = "abra";
    char *english_translation = alien_to_english(alien_word);
    printf("%s in alien language translates to %s in English.\n", alien_word, english_translation);
    free(english_translation);

    // Test English to alien translation
    char *english_word = "hello";
    char *alien_translation = english_to_alien(english_word);
    printf("%s in English translates to %s in alien language.\n", english_word, alien_translation);
    free(alien_translation);
}

int main() {
    // Test the alien language translator
    test_alien_language_translator();

    return 0;
}