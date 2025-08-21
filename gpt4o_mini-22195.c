//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// This is a fun Alien Language Translator!
// Our alien language is simple: 
// A = '@', B = '#', C = '%', D = '&', E = '!', 
// F = '*', G = '(', H = ')', I = '-', J = '+', 
// and so on, skipping letters in between.

// Function to translate English to Alien Language
void translateToAlien(char *input, char *output) {
    int i;
    for (i = 0; input[i] != '\0'; i++) {
        char ch = toupper(input[i]);
        switch(ch) {
            case 'A': output[i] = '@'; break;
            case 'B': output[i] = '#'; break;
            case 'C': output[i] = '%'; break;
            case 'D': output[i] = '&'; break;
            case 'E': output[i] = '!'; break;
            case 'F': output[i] = '*'; break;
            case 'G': output[i] = '('; break;
            case 'H': output[i] = ')'; break;
            case 'I': output[i] = '-'; break;
            case 'J': output[i] = '+'; break;
            case 'K': output[i] = '='; break;
            case 'L': output[i] = '`'; break;
            case 'M': output[i] = '~'; break;
            case 'N': output[i] = '{'; break;
            case 'O': output[i] = '}'; break;
            case 'P': output[i] = '['; break;
            case 'Q': output[i] = ']'; break;
            case 'R': output[i] = '|'; break;
            case 'S': output[i] = '\\'; break;
            case 'T': output[i] = ':'; break;
            case 'U': output[i] = ';'; break;
            case 'V': output[i] = '"'; break;
            case 'W': output[i] = '<'; break;
            case 'X': output[i] = '>'; break;
            case 'Y': output[i] = '?'; break;
            case 'Z': output[i] = '/'; break;
            default: output[i] = input[i]; // Copying non-alphabet characters
        }
    }
    output[i] = '\0'; // Null-terminate the output string
}

// Simple function to get user input and translate it
void getUserInputAndTranslate() {
    char input[256], translation[256];
    
    printf("🌟 Welcome to the Alien Language Translator! 🌟\n");
    printf("Please enter a phrase to translate to Alien Language:\n");
    
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    translateToAlien(input, translation);

    printf("✨ Your translation is: %s ✨\n", translation);
}

// The main function where the magic happens!
int main() {
    getUserInputAndTranslate();
    
    printf("\n🎉 Thank you for using the Alien Language Translator. 🎉\n");
    printf("🌌 Have a fantastic day traveling to alien worlds! 🌌\n");
    
    return 0;
}