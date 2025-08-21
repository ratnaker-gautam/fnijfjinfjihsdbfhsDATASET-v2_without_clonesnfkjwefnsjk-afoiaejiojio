//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 256

// Function to convert English to Alien Language
void translateToAlien(char *input, char *output) {
    for (int i = 0; input[i] != '\0'; i++) {
        switch(input[i]) {
            case 'a': output[i] = '@'; break;
            case 'e': output[i] = '3'; break;
            case 'i': output[i] = '!'; break;
            case 'o': output[i] = '0'; break;
            case 'u': output[i] = '#'; break;
            case 's': output[i] = '$'; break;
            case 't': output[i] = '7'; break;
            case 'l': output[i] = '|'; break;
            default: output[i] = input[i]; break;
        }
    }
    output[strlen(input)] = '\0'; // Null-terminate the output string
}

// Function to reverse translate from Alien Language to English
void translateToEnglish(char *alien, char *english) {
    for (int i = 0; alien[i] != '\0'; i++) {
        switch(alien[i]) {
            case '@': english[i] = 'a'; break;
            case '3': english[i] = 'e'; break;
            case '!': english[i] = 'i'; break;
            case '0': english[i] = 'o'; break;
            case '#': english[i] = 'u'; break;
            case '$': english[i] = 's'; break;
            case '7': english[i] = 't'; break;
            case '|': english[i] = 'l'; break;
            default: english[i] = alien[i]; break;
        }
    }
    english[strlen(alien)] = '\0'; // Null-terminate the output string
}

// Main function to drive the translator
int main() {
    char input[MAX_LENGTH];
    char alienTranslation[MAX_LENGTH];
    char englishTranslation[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English: ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove the newline character if present
    input[strcspn(input, "\n")] = 0;

    translateToAlien(input, alienTranslation);
    
    printf("Translated to Alien Language: %s\n", alienTranslation);
    
    printf("Do you want to reverse the translation? (yes/no): ");
    char response[4];
    fgets(response, 4, stdin);
    
    if (strcmp(response, "yes\n") == 0) {
        translateToEnglish(alienTranslation, englishTranslation);
        printf("Translated back to English: %s\n", englishTranslation);
    } else {
        printf("Goodbye, see you later in the Alien Universe!\n");
    }

    return 0;
}