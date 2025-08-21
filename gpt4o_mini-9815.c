//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Function prototypes
void greet();
void translateToAlien(char *input);
void translateWord(char *word);
int isVowel(char letter);

int main() {
    greet(); // Greet the user in our happy program!
    
    char input[MAX_LEN];

    printf("Enter a sentence to translate to Alien Language:\n");
    fgets(input, MAX_LEN, stdin); // Fetch user input

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = 0;

    printf("Translating...\n");
    translateToAlien(input); // Translate the input

    return 0; // End of the happy journey!
}

// Function to greet users
void greet() {
    printf("🚀 Welcome to the Happy Alien Language Translator! 🌌\n");
    printf("Let's have some fun translating your words!\n\n");
}

// Function to translate a sentence to Alien Language
void translateToAlien(char *input) {
    char *word;
    const char delim[2] = " "; // Delimiter for splitting words

    // Split the input into words
    word = strtok(input, delim);

    while (word != NULL) {
        translateWord(word); // Translate each word
        word = strtok(NULL, delim); // Get the next word
    }

    printf("\n🎉 Translation Complete! Enjoy your intergalactic communication! 🌠\n");
}

// Function to translate individual words to Alien Language
void translateWord(char *word) {
    int len = strlen(word);
    char alienWord[MAX_LEN]; // Prepare a buffer for the alien word
    int index = 0;

    // Process each character in the word
    for (int i = 0; i < len; i++) {
        if (isVowel(word[i])) {
            alienWord[index++] = word[i]; // Keep vowels as is
        } else {
            alienWord[index++] = word[i] + 2; // Shift consonants by +2
        }
    }
    
    alienWord[index] = '\0'; // Terminate the string
    printf("🚀 %s => %s\n", word, alienWord); // Show the translation
}

// Function to check if a character is a vowel
int isVowel(char letter) {
    letter = tolower(letter); // To make it case-insensitive
    return (letter == 'a' || letter == 'e' || letter == 'i' || 
            letter == 'o' || letter == 'u');
}