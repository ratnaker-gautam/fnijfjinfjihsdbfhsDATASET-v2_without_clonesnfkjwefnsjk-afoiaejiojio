//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to convert each character to the alien language
char convertCharToAlien(char c) {
    // Basic alien character conversion logic
    switch (c) {
        case 'a': return 'z';
        case 'b': return 'y';
        case 'c': return 'x';
        case 'd': return 'w';
        case 'e': return 'v';
        case 'f': return 'u';
        case 'g': return 't';
        case 'h': return 's';
        case 'i': return 'r';
        case 'j': return 'q';
        case 'k': return 'p';
        case 'l': return 'o';
        case 'm': return 'n';
        case 'n': return 'm';
        case 'o': return 'l';
        case 'p': return 'k';
        case 'q': return 'j';
        case 'r': return 'i';
        case 's': return 'h';
        case 't': return 'g';
        case 'u': return 'f';
        case 'v': return 'e';
        case 'w': return 'd';
        case 'x': return 'c';
        case 'y': return 'b';
        case 'z': return 'a';
        case ' ': return '*'; // Space to alien eye symbol
        default: return c; // All other characters remain unchanged
    }
}

// Function to translate string to alien language
void translateToAlien(char *input, char *output) {
    int length = strlen(input);
    
    // Start translating each character
    for (int i = 0; i < length; i++) {
        output[i] = convertCharToAlien(input[i]);
    }
    output[length] = '\0'; // Null-terminate the output string
}

// Function to reverse the translated string
void reverseString(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char input[MAX_LENGTH];
    char alienOutput[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("========================================\n");
    printf("Enter a string to translate into Alien Language:\n");
    
    // Read user input
    fgets(input, MAX_LENGTH, stdin);
    
    // Flush out the newline character
    input[strcspn(input, "\n")] = '\0'; 

    // Start translating to alien
    translateToAlien(input, alienOutput);

    // We are extra creative! Reversing the alien string as a final touch
    reverseString(alienOutput);

    // Display the result
    printf("Translating...\nYour Alien Language Translation is:\n");
    printf("%s\n", alienOutput);

    // Extra Feature: Give a little alien-related fun fact
    printf("Did you know? In some alien cultures, a smile is equivalent to a yawn!\\n");

    return 0;
}