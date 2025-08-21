//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define DICTIONARY_SIZE 50

// Structure to hold English to Alien language translations
typedef struct {
    char *english;
    char *alien;
} Translation;

// Initialize the translations
Translation dictionary[DICTIONARY_SIZE] = {
    {"hello", "zork"},
    {"world", "blab"},
    {"friend", "glub"},
    {"alien", "worp"},
    {"language", "florp"},
    {"translator", "doob"},
    {"computer", "bloop"},
    {"code", "snork"},
    {"program", "gronk"},
    {"earth", "gloob"},
    {"goodbye", "fleep"},
    {"yes", "yup"},
    {"no", "nah"},
    {"love", "blorp"},
    {"thank you", "skree"},
    {"please", "please"}, // keep the same for demonstration
};

// Function prototypes
void initializeDictionary();
char* translateWord(char* word);
void translateSentence(char* sentence);

int main() {
    char input[MAX_LENGTH];

    // Welcome message and instructions
    printf("Welcome to the Alien Language Translator!\n");
    printf("Type your English sentence below (type 'exit' to quit):\n");

    while (1) {
        printf(">> ");
        // Read input from user
        fgets(input, MAX_LENGTH, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Check if user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the translator! Goodbye!\n");
            break;
        }

        // Translate the input sentence
        translateSentence(input);
    }

    return 0;
}

// Function to initialize the dictionary (not strictly necessary in this case)
void initializeDictionary() {
    // This could be filled with more translations later if needed
}

// Function to translate a single word into alien language
char* translateWord(char* word) {
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, dictionary[i].english) == 0) {
            return dictionary[i].alien; // Found the translation
        }
    }
    return word; // Return the original word if no translation is found
}

// Function to translate a sentence into alien language
void translateSentence(char* sentence) {
    char* word;
    char translatedSentence[MAX_LENGTH] = ""; // To build the translated sentence
    char delimiter[] = " "; // Words are separated by spaces

    // Split sentence into words
    word = strtok(sentence, delimiter);
    while (word != NULL) {
        // Translate the word
        char* translatedWord = translateWord(word);
        // Concatenate translated word to the sentence
        if (strlen(translatedSentence) > 0) {
            strcat(translatedSentence, " "); // Add space before the next word
        }
        strcat(translatedSentence, translatedWord);
        word = strtok(NULL, delimiter); // Get the next word
    }

    // Output the translated sentence
    printf("Translated to Alien: %s\n", translatedSentence);
}