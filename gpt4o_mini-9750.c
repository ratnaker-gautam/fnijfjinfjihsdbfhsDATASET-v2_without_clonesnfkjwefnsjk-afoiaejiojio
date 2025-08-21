//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum length for the input string
#define MAX_INPUT_LENGTH 256

// Function prototypes
void translateToAlienLanguage(const char* input, char* output);
void printAlienTranslation(const char* alienTranslation);

int main() {
    char input[MAX_INPUT_LENGTH];
    char translated[MAX_INPUT_LENGTH];

    // Welcome message
    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a sentence to translate (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    
    // Get user input
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from the input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Translate the input to alien language
    translateToAlienLanguage(input, translated);
    
    // Print the translated alien language
    printAlienTranslation(translated);

    return 0;
}

void translateToAlienLanguage(const char* input, char* output) {
    // Conversion maps
    char alienCharacters[] = {'@', '#', '$', '%', '^', '&', '*', '(', ')', '!', '-', '=', '+', '{', '}', '[', ']', '|', ':', ';', '"', '\'', '<', '>', '?', '~', '/'};
    // Basic English alphabet
    char englishCharacters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
    int i;
    int outputIndex = 0;
    
    for (i = 0; input[i] != '\0'; i++) {
        // Translate only letters
        char character = input[i];
        
        // Check if character is an English letter
        if ((character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z')) {
            // Find the index in English letter array
            int index = character >= 'a' ? character - 'a' : character - 'A';
            // Select a corresponding alien character
            output[outputIndex++] = alienCharacters[index % (sizeof(alienCharacters) / sizeof(alienCharacters[0]))];
        } else {
            // Non-alphabetical characters stay the same
            output[outputIndex++] = character;
        }
    }
    
    // Null-terminate the output string
    output[outputIndex] = '\0';
}

void printAlienTranslation(const char* alienTranslation) {
    // Output the translated alien language
    printf("Translated to Alien Language:\n");
    printf("%s\n", alienTranslation);
}