//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Alien language dictionary
char *alien_dictionary[] = {
    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j",
    "k", "l", "m", "n", "o", "p", "q", "r", "s", "t",
    "u", "v", "w", "x", "y", "z",
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J",
    "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T",
    "U", "V", "W", "X", "Y", "Z",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
    " ", ",", ".", "?", "!", ":", ";", "-", "_", "+",
    "=", "*", "/", "%", "^", "&", "|", "(", ")", "[",
    "]", "{", "}", "<", ">", "#", "@", "$", "%", "^", "&",
    "*", "~", "`"
};

// Define the English language dictionary
char *english_dictionary[] = {
    "Alpha", "Beta", "Gamma", "Delta", "Epsilon", "Zeta", "Eta", "Theta", "Iota", "Kappa",
    "Lambda", "Mu", "Nu", "Xi", "Omicron", "Pi", "Rho", "Sigma", "Tau", "Upsilon",
    "Phi", "Chi", "Psi", "Omega",
    "alpha", "beta", "gamma", "delta", "epsilon", "zeta", "eta", "theta", "iota", "kappa",
    "lambda", "mu", "nu", "xi", "omicron", "pi", "rho", "sigma", "tau", "upsilon",
    "phi", "chi", "psi", "omega",
    "Zero", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine",
    "space", "comma", "period", "question mark", "exclamation mark", "colon", "semicolon", "hyphen", "underscore", "plus",
    "equals", "asterisk", "slash", "percent", "caret", "ampersand", "pipe", "left parenthesis", "right parenthesis", "left bracket",
    "right bracket", "left brace", "right brace", "less than", "greater than", "hash tag", "at sign", "dollar sign", "percent sign", "caret", "ampersand",
    "asterisk", "tilde", "backtick"
};

// Translate an Alien word to English
char *alien_to_english(char *alien_word) {
    // Allocate memory for the English translation
    char *english_translation = malloc(strlen(alien_word) + 1);

    // Translate each character in the Alien word
    for (int i = 0; i < strlen(alien_word); i++) {
        // Find the index of the Alien character in the dictionary
        int alien_index = -1;
        for (int j = 0; j < sizeof(alien_dictionary) / sizeof(char *); j++) {
            if (strcmp(alien_word[i], alien_dictionary[j]) == 0) {
                alien_index = j;
                break;
            }
        }

        // If the Alien character was not found in the dictionary, return an error
        if (alien_index == -1) {
            free(english_translation);
            return "Error: Alien character not found in dictionary";
        }

        // Translate the Alien character to English
        english_translation[i] = english_dictionary[alien_index];
    }

    // Add a null terminator to the English translation
    english_translation[strlen(alien_word)] = '\0';

    // Return the English translation
    return english_translation;
}

// Translate an English word to Alien
char *english_to_alien(char *english_word) {
    // Allocate memory for the Alien translation
    char *alien_translation = malloc(strlen(english_word) + 1);

    // Translate each character in the English word
    for (int i = 0; i < strlen(english_word); i++) {
        // Find the index of the English character in the dictionary
        int english_index = -1;
        for (int j = 0; j < sizeof(english_dictionary) / sizeof(char *); j++) {
            if (strcmp(english_word[i], english_dictionary[j]) == 0) {
                english_index = j;
                break;
            }
        }

        // If the English character was not found in the dictionary, return an error
        if (english_index == -1) {
            free(alien_translation);
            return "Error: English character not found in dictionary";
        }

        // Translate the English character to Alien
        alien_translation[i] = alien_dictionary[english_index];
    }

    // Add a null terminator to the Alien translation
    alien_translation[strlen(english_word)] = '\0';

    // Return the Alien translation
    return alien_translation;
}

// Print the Alien language dictionary
void print_alien_dictionary() {
    printf("Alien Language Dictionary:\n");
    for (int i = 0; i < sizeof(alien_dictionary) / sizeof(char *); i++) {
        printf("%s\n", alien_dictionary[i]);
    }
}

// Print the English language dictionary
void print_english_dictionary() {
    printf("English Language Dictionary:\n");
    for (int i = 0; i < sizeof(english_dictionary) / sizeof(char *); i++) {
        printf("%s\n", english_dictionary[i]);
    }
}

int main() {
    // Print the Alien and English language dictionaries
    print_alien_dictionary();
    print_english_dictionary();

    // Get the input word from the user
    char input_word[256];
    printf("Enter the word you want to translate: ");
    scanf("%s", input_word);

    // Translate the input word from Alien to English
    char *english_translation = alien_to_english(input_word);
    printf("Alien to English: %s\n", english_translation);

    // Translate the input word from English to Alien
    char *alien_translation = english_to_alien(input_word);
    printf("English to Alien: %s\n", alien_translation);

    return 0;
}