//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 100

// Declare the dictionary
struct word {
    char alien[MAX_WORD_LENGTH];
    char english[MAX_WORD_LENGTH];
};
struct word dictionary[MAX_DICTIONARY_SIZE];

// Declare the translation functions
void translate_alien_to_english(char *alien, char *english);
void translate_english_to_alien(char *english, char *alien);

// Main function
int main() {
    // Initialize the dictionary
    strcpy(dictionary[0].alien, "a");
    strcpy(dictionary[0].english, "the");
    strcpy(dictionary[1].alien, "b");
    strcpy(dictionary[1].english, "of");
    strcpy(dictionary[2].alien, "c");
    strcpy(dictionary[2].english, "and");
    strcpy(dictionary[3].alien, "d");
    strcpy(dictionary[3].english, "a");
    strcpy(dictionary[4].alien, "e");
    strcpy(dictionary[4].english, "to");
    strcpy(dictionary[5].alien, "f");
    strcpy(dictionary[5].english, "in");
    strcpy(dictionary[6].alien, "g");
    strcpy(dictionary[6].english, "is");
    strcpy(dictionary[7].alien, "h");
    strcpy(dictionary[7].english, "that");
    strcpy(dictionary[8].alien, "i");
    strcpy(dictionary[8].english, "it");
    strcpy(dictionary[9].alien, "j");
    strcpy(dictionary[9].english, "was");

    // Get the input sentence
    char input[100];
    printf("Enter the sentence to be translated: ");
    gets(input);

    // Translate the sentence
    char output[100];
    translate_alien_to_english(input, output);

    // Print the translated sentence
    printf("The translated sentence is: %s\n", output);

    return 0;
}

// Translate alien to English
void translate_alien_to_english(char *alien, char *english) {
    // Initialize the output string
    english[0] = '\0';

    // Loop through the words in the input string
    char *word = strtok(alien, " ");
    while (word != NULL) {
        // Find the English translation of the word
        char *translation = NULL;
        for (int i = 0; i < MAX_DICTIONARY_SIZE; i++) {
            if (strcmp(word, dictionary[i].alien) == 0) {
                translation = dictionary[i].english;
                break;
            }
        }

        // If the word was not found in the dictionary, add it to the output string as is
        if (translation == NULL) {
            strcat(english, word);
        } else {
            // Otherwise, add the English translation to the output string
            strcat(english, translation);
        }

        // Add a space to the output string
        strcat(english, " ");

        // Get the next word in the input string
        word = strtok(NULL, " ");
    }
}

// Translate English to alien
void translate_english_to_alien(char *english, char *alien) {
    // Initialize the output string
    alien[0] = '\0';

    // Loop through the words in the input string
    char *word = strtok(english, " ");
    while (word != NULL) {
        // Find the alien translation of the word
        char *translation = NULL;
        for (int i = 0; i < MAX_DICTIONARY_SIZE; i++) {
            if (strcmp(word, dictionary[i].english) == 0) {
                translation = dictionary[i].alien;
                break;
            }
        }

        // If the word was not found in the dictionary, add it to the output string as is
        if (translation == NULL) {
            strcat(alien, word);
        } else {
            // Otherwise, add the alien translation to the output string
            strcat(alien, translation);
        }

        // Add a space to the output string
        strcat(alien, " ");

        // Get the next word in the input string
        word = strtok(NULL, " ");
    }
}