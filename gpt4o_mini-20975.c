//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 100
#define ALIEN_BUFFER_LENGTH 300

// Function to translate a character to alien script
char translateChar(char ch) {
    // Simple substitution cipher for English letters to Alien language
    switch(ch) {
        case 'A': return '@'; case 'B': return '8'; case 'C': return '{';
        case 'D': return 'D'; case 'E': return '3'; case 'F': return '#';
        case 'G': return '6'; case 'H': return 'H'; case 'I': return '!';
        case 'J': return 'J'; case 'K': return 'K'; case 'L': return '1';
        case 'M': return 'M'; case 'N': return 'N'; case 'O': return '0';
        case 'P': return 'P'; case 'Q': return 'Q'; case 'R': return '2';
        case 'S': return '5'; case 'T': return '7'; case 'U': return 'µ';
        case 'V': return 'V'; case 'W': return 'W'; case 'X': return 'X';
        case 'Y': return '¥'; case 'Z': return '2';
        case 'a': return 'α'; case 'b': return 'β'; case 'c': return 'ç';
        case 'd': return 'δ'; case 'e': return 'ε'; case 'f': return 'φ';
        case 'g': return 'γ'; case 'h': return 'η'; case 'i': return 'ι';
        case 'j': return 'ξ'; case 'k': return 'κ'; case 'l': return 'λ';
        case 'm': return 'μ'; case 'n': return 'ν'; case 'o': return 'ο';
        case 'p': return 'π'; case 'q': return 'θ'; case 'r': return 'ρ';
        case 's': return 'σ'; case 't': return 'τ'; case 'u': return 'υ';
        case 'v': return 'ω'; case 'w': return 'ω'; case 'x': return 'χ';
        case 'y': return 'ψ'; case 'z': return 'ζ'; 
        default: return ch; // non-alphabet characters are returned unchanged
    }
}

// Function to convert an English string to Alien Language
void translateToAlien(const char* english, char* alien) {
    int length = strlen(english);
    for (int i = 0; i < length; i++) {
        alien[i] = translateChar(english[i]);
    }
    alien[length] = '\0'; // Null terminate the alien string
}

int main() {
    char english[MAX_INPUT_LENGTH];
    char alien[ALIEN_BUFFER_LENGTH];
    
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a phrase in English (up to %d characters):\n", MAX_INPUT_LENGTH - 1);
    
    fgets(english, sizeof(english), stdin);
    
    // Remove newline character if present
    size_t length = strlen(english);
    if (length > 0 && english[length - 1] == '\n') {
        english[length - 1] = '\0';
    }

    // Translate to Alien Language
    translateToAlien(english, alien);
    
    // Output the translated string
    printf("Translated to Alien Language:\n%s\n", alien);
    
    return 0;
}