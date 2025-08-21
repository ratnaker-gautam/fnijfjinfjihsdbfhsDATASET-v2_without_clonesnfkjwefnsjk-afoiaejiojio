//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define constants for maximum length of input and alien dictionary size
#define MAX_LEN 256
#define DICTIONARY_SIZE 26

// Function prototypes
void initializeAlienDictionary(char alienDict[DICTIONARY_SIZE]);
void translateToAlienLanguage(const char *input, char *output, const char alienDict[DICTIONARY_SIZE]);

int main() {
    // Array to store user input and the translated output
    char input[MAX_LEN];
    char output[MAX_LEN];

    // Array for the alien language dictionary
    char alienDict[DICTIONARY_SIZE];

    // Initialize the alien dictionary
    initializeAlienDictionary(alienDict);

    // Prompt user for input
    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a string to translate (max %d characters): ", MAX_LEN - 1);
    fgets(input, MAX_LEN, stdin);

    // Remove newline character from the input if present
    input[strcspn(input, "\n")] = '\0';

    // Translate the input into alien language
    translateToAlienLanguage(input, output, alienDict);

    // Output the translated alien language
    printf("Translated to Alien Language: %s\n", output);

    return 0;
}

// Initializes the alien dictionary with character mappings
void initializeAlienDictionary(char alienDict[DICTIONARY_SIZE]) {
    // Fill the dictionary with alien character equivalents for alphabets
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        // Simple mapping: a->b, b->c, ..., z->a
        alienDict[i] = (i + 1) % DICTIONARY_SIZE + 'a';
    }
}

// Translates the input string to the alien language using the provided dictionary
void translateToAlienLanguage(const char *input, char *output, const char alienDict[DICTIONARY_SIZE]) {
    // Index for the output
    int output_index = 0;

    // Iterate through each character in the input string
    for (int i = 0; input[i] != '\0' && output_index < MAX_LEN - 1; i++) {
        char current_char = input[i];
        if (current_char >= 'a' && current_char <= 'z') {
            // Translate lowercase letters
            output[output_index++] = alienDict[current_char - 'a'];
        } else if (current_char >= 'A' && current_char <= 'Z') {
            // Translate uppercase letters by converting to lowercase first
            output[output_index++] = alienDict[current_char - 'A'] - 32; // Subtracting to convert to uppercase
        } else {
            // Any non-alphabetic character remains unchanged
            output[output_index++] = current_char;
        }
    }

    // Null terminate the output string
    output[output_index] = '\0';
}