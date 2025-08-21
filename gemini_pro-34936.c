//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Create a struct to store the alien language dictionary
typedef struct {
    char *alien_word;
    char *english_translation;
} alien_dictionary_entry;

// Create an array of alien language dictionary entries
alien_dictionary_entry dictionary[] = {
    {"a", "apple"},
    {"b", "banana"},
    {"c", "cat"},
    {"d", "dog"},
    {"e", "elephant"},
    {"f", "fish"},
    {"g", "goat"},
    {"h", "horse"},
    {"i", "ice cream"},
    {"j", "juice"},
    {"k", "kangaroo"},
    {"l", "lion"},
    {"m", "monkey"},
    {"n", "nut"},
    {"o", "orange"},
    {"p", "pineapple"},
    {"q", "queen"},
    {"r", "rabbit"},
    {"s", "snake"},
    {"t", "tiger"},
    {"u", "umbrella"},
    {"v", "violin"},
    {"w", "watermelon"},
    {"x", "x-ray"},
    {"y", "yacht"},
    {"z", "zebra"}
};

// Create a function to translate an alien word into English
char *translate_alien_word(char *alien_word) {
    // Loop through the dictionary to find the alien word
    for (int i = 0; i < sizeof(dictionary) / sizeof(alien_dictionary_entry); i++) {
        if (strcmp(dictionary[i].alien_word, alien_word) == 0) {
            // Return the English translation of the alien word
            return dictionary[i].english_translation;
        }
    }

    // If the alien word is not found in the dictionary, return NULL
    return NULL;
}

// Create a function to translate an English word into an alien word
char *translate_english_word(char *english_word) {
    // Loop through the dictionary to find the English word
    for (int i = 0; i < sizeof(dictionary) / sizeof(alien_dictionary_entry); i++) {
        if (strcmp(dictionary[i].english_translation, english_word) == 0) {
            // Return the alien word of the English word
            return dictionary[i].alien_word;
        }
    }

    // If the English word is not found in the dictionary, return NULL
    return NULL;
}

// Create a function to test the alien language translator
void test_alien_language_translator() {
    // Create an array of alien words to translate
    char *alien_words[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"};

    // Create an array of English words to translate
    char *english_words[] = {"apple", "banana", "cat", "dog", "elephant", "fish", "goat", "horse", "ice cream", "juice", "kangaroo", "lion", "monkey", "nut", "orange", "pineapple", "queen", "rabbit", "snake", "tiger", "umbrella", "violin", "watermelon", "x-ray", "yacht", "zebra"};

    // Loop through the alien words and translate them into English
    for (int i = 0; i < sizeof(alien_words) / sizeof(char *); i++) {
        char *english_translation = translate_alien_word(alien_words[i]);
        printf("%s = %s\n", alien_words[i], english_translation);
    }

    // Loop through the English words and translate them into alien words
    for (int i = 0; i < sizeof(english_words) / sizeof(char *); i++) {
        char *alien_word = translate_english_word(english_words[i]);
        printf("%s = %s\n", english_words[i], alien_word);
    }
}

// Main function
int main() {
    // Test the alien language translator
    test_alien_language_translator();

    return 0;
}