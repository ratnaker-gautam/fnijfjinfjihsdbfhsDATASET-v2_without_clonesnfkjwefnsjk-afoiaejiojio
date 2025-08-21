//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to map English characters to Alien language
char alienChar(char ch) {
    // Implement a simple mapping of English letters to Alien characters
    switch (ch) {
        case 'a': return '@';
        case 'b': return '8';
        case 'e': return '3';
        case 'g': return '6';
        case 'l': return '1';
        case 'o': return '0';
        case 's': return '5';
        case 't': return '7';
        default: return ch; // Non-mapped characters remain the same
    }
}

// Function to translate a given sentence to Alien language
char* translateToAlien(char* sentence) {
    int length = strlen(sentence);
    char* alienSentence = (char*)malloc(length + 1); // Allocate memory for the translated sentence
    if (!alienSentence) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1); // Exit if memory allocation fails
    }

    for (int i = 0; i < length; i++) {
        alienSentence[i] = alienChar(sentence[i]); // Convert each character
    }

    alienSentence[length] = '\0'; // Null-terminate the string
    return alienSentence; // Return the translated sentence
}

// Function to display the translated Alien sentence to the user
void displayTranslation(char* original, char* translated) {
    printf("Original Sentence: %s\n", original);
    printf("Translated Sentence: %s\n", translated);
}

int main() {
    // Use a generous buffer for user input
    char inputBuffer[256];

    // Introduction to the alien language translator
    printf("Welcome to the Alien Language Translator!\n");
    printf("Transform your words into an alien dialect.\n");

    // User prompt to enter a sentence
    printf("Enter a sentence to translate: ");
    fgets(inputBuffer, sizeof(inputBuffer), stdin);

    // Remove newline character from input if present
    inputBuffer[strcspn(inputBuffer, "\n")] = '\0';

    // Translating the input sentence to Alien language
    char* alienTranslation = translateToAlien(inputBuffer);

    // Display the results
    displayTranslation(inputBuffer, alienTranslation);

    // Free the allocated memory for the translation
    free(alienTranslation);

    // Conclusion message
    printf("Thank you for using the Alien Language Translator! Beam me up, Scotty!\n");

    return 0; // Exit the program successfully
}