//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to generate a random alien word based on given word length
char* generateAlienWord(int length) {
    static char alienWord[100];
    const char *alienChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-!@#$%^&*()";
    int alienCharsLength = strlen(alienChars);

    for (int i = 0; i < length; i++) {
        alienWord[i] = alienChars[rand() % alienCharsLength];
    }
    alienWord[length] = '\0'; // Null terminate the string
    return alienWord;
}

// Function to translate an English phrase to Alien Language
char* translateToAlien(char *phrase) {
    static char translation[500];
    char *token;
    char delimiter[] = " ";
    char alienWord[100];
    translation[0] = '\0'; // Initialize the translation

    token = strtok(phrase, delimiter);
    while (token != NULL) {
        // For each word in the phrase, generate an alien word
        int length = strlen(token) + (rand() % 3); // length of alien word will vary
        strcpy(alienWord, generateAlienWord(length));

        // Concatenate alien word to translation
        strcat(translation, alienWord);
        strcat(translation, " "); // Add a space between words

        token = strtok(NULL, delimiter); // Move to the next word
    }

    return translation; // Return the complete translated phrase
}

int main() {
    char phrase[256];
    
    // Seed random number generator
    srand(time(NULL));

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a phrase in English (up to 256 characters): ");
    fgets(phrase, sizeof(phrase), stdin);
    
    // Remove trailing newline character from fgets
    phrase[strcspn(phrase, "\n")] = '\0';

    char* alienTranslation = translateToAlien(phrase);
    printf("Translated to Alien Language: %s\n", alienTranslation);

    return 0;
}