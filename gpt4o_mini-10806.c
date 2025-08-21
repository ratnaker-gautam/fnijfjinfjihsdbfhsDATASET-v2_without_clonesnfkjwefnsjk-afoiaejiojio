//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants for the Alien Language
#define MAX_WORD_LENGTH 50
#define MAX_DICTIONARY_SIZE 100

// Structure to hold the English to Alien translations
typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

// Function prototypes
void initializeDictionary(Translation *dictionary, int *size);
void translateToAlien(Translation *dictionary, int size, const char *sentence);
void printDictionary(Translation *dictionary, int size);

int main() {
    Translation dictionary[MAX_DICTIONARY_SIZE];
    int size = 0;
    char inputSentence[256];

    // Initialize the translation dictionary
    initializeDictionary(dictionary, &size);
    
    printf("Welcome to the C Alien Language Translator!\n");
    printDictionary(dictionary, size);
    
    // Read a sentence to translate
    printf("Enter an English sentence to translate (exit to quit):\n");
    while (1) {
        printf("> ");
        fgets(inputSentence, sizeof(inputSentence), stdin);
        // Remove newline character at the end
        inputSentence[strcspn(inputSentence, "\n")] = 0;

        // Check for exit condition
        if (strcmp(inputSentence, "exit") == 0) {
            break;
        }

        // Translate the input sentence to Alien language
        translateToAlien(dictionary, size, inputSentence);
    }

    printf("Thank you for using the translator!\n");
    return 0;
}

// Populate the dictionary with some predefined translations
void initializeDictionary(Translation *dictionary, int *size) {
    // Define some sample translations
    strcpy(dictionary[*size].english, "hello");
    strcpy(dictionary[*size].alien, "zkarn");
    (*size)++;
    
    strcpy(dictionary[*size].english, "world");
    strcpy(dictionary[*size].alien, "plorax");
    (*size)++;

    strcpy(dictionary[*size].english, "cat");
    strcpy(dictionary[*size].alien, "meowox");
    (*size)++;

    strcpy(dictionary[*size].english, "dog");
    strcpy(dictionary[*size].alien, "barkos");
    (*size)++;

    strcpy(dictionary[*size].english, "friend");
    strcpy(dictionary[*size].alien, "frznd");
    (*size)++;

    strcpy(dictionary[*size].english, "code");
    strcpy(dictionary[*size].alien, "conkl");
    (*size)++;
}

// Translate the given sentence to Alien language
void translateToAlien(Translation *dictionary, int size, const char *sentence) {
    char *token;
    char translated[MAX_WORD_LENGTH * 10] = "";
    char temp[MAX_WORD_LENGTH];

    // Tokenize the sentence based on spaces
    token = strtok((char*)sentence, " ");
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < size; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                strcat(translated, dictionary[i].alien);
                strcat(translated, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            snprintf(temp, sizeof(temp), "[%s]", token); // Indicate unknown words
            strcat(translated, temp);
            strcat(translated, " ");
        }
        token = strtok(NULL, " ");
    }
    
    printf("Translated to Alien Language: %s\n", translated);
}

// Print the translation dictionary
void printDictionary(Translation *dictionary, int size) {
    printf("Translation Dictionary:\n");
    for (int i = 0; i < size; i++) {
        printf("  %s -> %s\n", dictionary[i].english, dictionary[i].alien);
    }
}