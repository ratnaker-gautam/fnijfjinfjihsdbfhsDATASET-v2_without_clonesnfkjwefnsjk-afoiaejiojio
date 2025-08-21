//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Alien translation rules (example mappings)
#define ALIEN_VOWEL_A    '@'
#define ALIEN_VOWEL_E    '#'
#define ALIEN_VOWEL_I    '!'
#define ALIEN_VOWEL_O    '$'
#define ALIEN_VOWEL_U    '%'

// Function to translate English to Alien Language
void translateToAlien(char *input, char *output) {
    int i = 0;
    int j = 0;

    while (input[i] != '\0') {
        // Translate vowels
        if (input[i] == 'a' || input[i] == 'A') {
            output[j++] = ALIEN_VOWEL_A;
        } 
        else if (input[i] == 'e' || input[i] == 'E') {
            output[j++] = ALIEN_VOWEL_E;
        } 
        else if (input[i] == 'i' || input[i] == 'I') {
            output[j++] = ALIEN_VOWEL_I;
        } 
        else if (input[i] == 'o' || input[i] == 'O') {
            output[j++] = ALIEN_VOWEL_O;
        } 
        else if (input[i] == 'u' || input[i] == 'U') {
            output[j++] = ALIEN_VOWEL_U;
        } 
        else {
            output[j++] = input[i]; // Copy consonants directly
        }
        i++;
    }
    output[j] = '\0'; // Null-terminate the output string
}

// Main function
int main() {
    char input[256];
    char output[256];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a sentence in English (max 255 characters): ");
    
    // Read user input
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if it exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Translate input to Alien language
    translateToAlien(input, output);

    // Print the translated output
    printf("Translated to Alien Language: %s\n", output);

    return 0;
}