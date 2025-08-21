//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Alien language dictionary
struct alien_dict {
    char *alien_word;
    char *english_word;
};

// Initialize the Alien language dictionary
struct alien_dict alien_dictionary[] = {
    {"agl", "hello"},
    {"bzzz", "goodbye"},
    {"chzzz", "thank you"},
    {"dzzz", "yes"},
    {"ezzz", "no"},
    {"fzzz", "please"},
    {"gzzz", "excuse me"},
    {"hzzz", "I'm sorry"},
    {"ijjj", "what"},
    {"kjjj", "who"},
    {"ljjj", "where"},
    {"mjjj", "when"},
    {"njjj", "why"},
    {"ojjj", "how"},
    {"pjjj", "much"},
};

// Get the number of words in the Alien language dictionary
int get_alien_dict_size() {
    return sizeof(alien_dictionary) / sizeof(struct alien_dict);
}

// Translate an Alien word to English
char *translate_alien_word(char *alien_word) {
    int i;
    int alien_dict_size = get_alien_dict_size();

    // Loop through the Alien language dictionary
    for (i = 0; i < alien_dict_size; i++) {
        // If the Alien word matches a word in the dictionary, return the English translation
        if (strcmp(alien_word, alien_dictionary[i].alien_word) == 0) {
            return alien_dictionary[i].english_word;
        }
    }

    // If the Alien word is not found in the dictionary, return NULL
    return NULL;
}

// Translate an English sentence to Alien
char *translate_english_sentence(char *english_sentence) {
    char *alien_sentence = malloc(strlen(english_sentence) * 3 + 1); // Allocate memory for the Alien sentence
    char *alien_word;
    char *english_word;
    char *p;

    // Loop through the English sentence
    p = strtok(english_sentence, " ");
    while (p != NULL) {
        // Translate the English word to Alien
        alien_word = translate_alien_word(p);

        // If the English word is not found in the dictionary, leave it as is
        if (alien_word == NULL) {
            alien_word = p;
        }

        // Append the Alien word to the Alien sentence
        strcat(alien_sentence, alien_word);
        strcat(alien_sentence, " ");

        // Get the next English word
        p = strtok(NULL, " ");
    }

    // Return the Alien sentence
    return alien_sentence;
}

// Main function
int main() {
    char *english_sentence = "Hello, how are you?";
    char *alien_sentence;

    // Translate the English sentence to Alien
    alien_sentence = translate_english_sentence(english_sentence);

    // Print the Alien sentence
    printf("Alien sentence: %s\n", alien_sentence);

    return 0;
}