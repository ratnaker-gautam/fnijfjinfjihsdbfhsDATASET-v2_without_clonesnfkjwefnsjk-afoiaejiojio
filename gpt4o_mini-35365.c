//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Artistic and functional representation of Alien Language Translator
#define MAX_BUFFER 1024
#define ALIEN_WORD_COUNT 10
#define MAX_WORD_LENGTH 20

// Function prototype declarations
void translateToAlien(char *input, char *output);
void initAlienDictionary(char alienWords[ALIEN_WORD_COUNT][MAX_WORD_LENGTH]);
void printInstructions();

int main() {
    char alienWords[ALIEN_WORD_COUNT][MAX_WORD_LENGTH];
    char input[MAX_BUFFER];
    char output[MAX_BUFFER];

    // Initialize the alien dictionary
    initAlienDictionary(alienWords);

    // Show instructions to the user
    printInstructions();

    // Infinite loop for continuous translations
    while (1) {
        printf("\nEnter text to translate (or type 'exit' to quit): ");
        fgets(input, MAX_BUFFER, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Alien Language Translator. Farewell!\n");
            break; // Exit the loop if the user types 'exit'
        }

        // Translate the input text to alien language
        translateToAlien(input, output);
        printf("Translated to Alien Language: %s\n", output);
    }

    return 0;
}

// Function to initialize the alien dictionary with example words
void initAlienDictionary(char alienWords[ALIEN_WORD_COUNT][MAX_WORD_LENGTH]) {
    const char *words[ALIEN_WORD_COUNT] = {
        "hello", "goodbye", "friend", "moon", "star", 
        "water", "fire", "earth", "wind", "life"
    };
    
    for (int i = 0; i < ALIEN_WORD_COUNT; i++) {
        strncpy(alienWords[i], words[i], MAX_WORD_LENGTH);
    }
}

// Function to translate input text to an alien language
void translateToAlien(char *input, char *output) {
    char *alienWords[ALIEN_WORD_COUNT] = {
        "Xylo", "Zinta", "Vlar", "Qara", "Fusko",
        "Luna", "Pyrit", "Terra", "Veor", "Eira"
    };
    
    char *token = strtok(input, " "); // Tokenize the input by spaces
    output[0] = '\0'; // Initialize output string

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < ALIEN_WORD_COUNT; i++) {
            // If a matching word is found, replace it with the alien word
            if (strcmp(token, alienWords[i]) == 0) {
                strcat(output, alienWords[i]);
                strcat(output, " "); // Append a space for separation
                found = 1;
                break;
            }
        }
        // If the word was not found, keep it as is
        if (!found) {
            strcat(output, token);
            strcat(output, " ");
        }
        
        token = strtok(NULL, " "); // Continue to the next token
    }

    // Remove trailing space if present
    if (output[strlen(output) - 1] == ' ') {
        output[strlen(output) - 1] = '\0';
    }
}

// Function to print the instructions for the user
void printInstructions() {
    printf("Welcome to the Alien Language Translator!\n");
    printf("This program translates specific English words into an alien language.\n");
    printf("Type a sentence using the following words:\n");
    printf("hello, goodbye, friend, moon, star, water, fire, earth, wind, life\n");
    printf("Type 'exit' to quit the translator.\n\n");
}