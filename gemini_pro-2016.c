//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
// Greetings from the cosmos, fellow earthlings! Let us establish a linguistic bridge between our worlds.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Galactic Rosetta Stone: Alien language to English translation lexicon
const char *alien_to_english[] = {
    "yaflix", "indeed",
    "flivaks", "to be",
    "choofa", "wisdom",
    "nargle", "harmony",
    "blorf", "peace",
    "horgon", "love"
};

// Reverse Rosetta Stone: English to Alien language translation lexicon
const char *english_to_alien[] = {
    "indeed", "yaflix",
    "to be", "flivaks",
    "wisdom", "choofa",
    "harmony", "nargle",
    "peace", "blorf",
    "love", "horgon"
};

// Function to translate from Alien to English
int alien_to_english_translation(char *alien_message, char *english_translation) {
    int i, success = 1;
    char *word;

    // Tokenize the Alien message into individual words
    word = strtok(alien_message, " ");

    // Iterate over each word in the Alien message and look up its English translation
    while (word != NULL) {
        success = 0;
        for (i = 0; i < sizeof(alien_to_english) / sizeof(char*); i++) {
            if (strcmp(word, alien_to_english[i]) == 0) {
                strcat(english_translation, english_to_alien[i]);
                strcat(english_translation, " ");
                success = 1;
                break;
            }
        }

        // If the word is not found in the lexicon, indicate the translation failed
        if (!success) {
            strcat(english_translation, "???");
            strcat(english_translation, " ");
        }

        // Get the next word in the Alien message
        word = strtok(NULL, " ");
    }

    return success;
}

// Function to translate from English to Alien
int english_to_alien_translation(char *english_message, char *alien_translation) {
    int i, success = 1;
    char *word;

    // Tokenize the English message into individual words
    word = strtok(english_message, " ");

    // Iterate over each word in the English message and look up its Alien translation
    while (word != NULL) {
        success = 0;
        for (i = 0; i < sizeof(english_to_alien) / sizeof(char*); i++) {
            if (strcmp(word, english_to_alien[i]) == 0) {
                strcat(alien_translation, alien_to_english[i]);
                strcat(alien_translation, " ");
                success = 1;
                break;
            }
        }

        // If the word is not found in the lexicon, indicate the translation failed
        if (!success) {
            strcat(alien_translation, "???");
            strcat(alien_translation, " ");
        }

        // Get the next word in the English message
        word = strtok(NULL, " ");
    }

    return success;
}

int main() {
    // Greetings from Earth, dear alien friends!
    char earth_greeting[] = "Hello, we come in peace.";

    // Alien response to Earth's greeting
    char alien_response[100] = "";

    // Attempt the translation from English to Alien
    english_to_alien_translation(earth_greeting, alien_response);

    // Display the Alien response
    printf("Alien Response: %s\n\n", alien_response);

    // The curious humans decide to translate the Alien response back into English
    char english_translation[100] = "";

    // Attempt the translation from Alien to English
    alien_to_english_translation(alien_response, english_translation);

    // Display the English translation
    printf("English Translation: %s\n", english_translation);

    return 0;
}