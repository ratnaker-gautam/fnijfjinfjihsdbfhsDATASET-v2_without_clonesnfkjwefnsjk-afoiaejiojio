//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: authentic
// Earthling, this code will translate your feeble attempts at communication into our superior Alien language. Brace yourself for enlightenment!

#include <stdio.h>
#include <string.h>

// Galactic Federation Standard Translation Table
char* alien_lang[] = {"Ektaflek", "Blorf", "Chortle", "Dinglehop", "Flibber", "Glorp", "Hizzle", "Jibber", "Klunker", "Lumber"};

// Earthling-Alien Dictionary
typedef struct {
    char* earthling;
    char* alien;
} earthling_alien_pair;

earthling_alien_pair dictionary[] = {
    {"hello", "Ektaflek"},
    {"goodbye", "Blorf"},
    {"thank you", "Chortle"},
    {"please", "Dinglehop"},
    {"yes", "Flibber"},
    {"no", "Glorp"},
    {"I am", "Hizzle"},
    {"you are", "Jibber"},
    {"we are", "Klunker"},
    {"they are", "Lumber"}
};

// Function to translate an Earthling word to Alien
char* translate_word(char* word) {
    // Initialize the translation to an empty string
    char* translation = "";

    // Search through the dictionary for the matching Earthling word
    for (int i = 0; i < sizeof(dictionary) / sizeof(earthling_alien_pair); i++) {
        if (strcmp(word, dictionary[i].earthling) == 0) {
            // Earthling word found! Translate it.
            translation = dictionary[i].alien;
            break;
        }
    }

    // If the Earthling word is not found, return the original word
    if (strlen(translation) == 0) translation = word;

    // Return the translation
    return translation;
}

// Function to translate an Earthling sentence to Alien
char* translate_sentence(char* sentence) {
    // Initialize the translation to an empty string
    char* translation = "";

    // Tokenize the sentence into words
    char* tokens = strtok(sentence, " ");
    while (tokens != NULL) {
        // Translate each word
        char* translated_word = translate_word(tokens);

        // Append the translated word to the translation
        strcat(translation, translated_word);
        strcat(translation, " ");

        // Get the next word
        tokens = strtok(NULL, " ");
    }

    // Remove the trailing space
    translation[strlen(translation) - 1] = '\0';

    // Return the translation
    return translation;
}

// Main function - where the magic happens
int main() {
    // Initialize the Earthling sentence
    char earthling_sentence[] = "Hello there, my friend!";

    // Translate the Earthling sentence to Alien
    char* alien_sentence = translate_sentence(earthling_sentence);

    // Print the translation
    printf("Earthling sentence: %s\n", earthling_sentence);
    printf("Alien sentence: %s\n", alien_sentence);

    // End communication sequence.
    printf("May your transmission be received with clarity. Xylophons out!");

    return 0;
}