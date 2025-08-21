//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 100
#define MAX_MORSE 6 // Maximum number of dots/dashes per character

// Morse code representation for each letter and digit
const char* morseCode[] = {
    ".-",    // A
    "-...",  // B
    "-.-.",  // C
    "-..",   // D
    ".",     // E
    "..-.",  // F
    "--.",   // G
    "....",  // H
    "..",    // I
    ".---",  // J
    "-.-",   // K
    ".-..",  // L
    "--",    // M
    "-.",    // N
    "---",   // O
    ".--.",  // P
    "--.-",  // Q
    ".-.",   // R
    "...",   // S
    "-",     // T
    "..-",   // U
    "...-",  // V
    ".--",   // W
    "-..-",  // X
    "-.--",  // Y
    "--..",  // Z
    "-----",  // 0
    ".----",  // 1
    "..---",  // 2
    "...--",  // 3
    "....-",  // 4
    ".....",  // 5
    "-....",  // 6
    "--...",  // 7
    "---..",  // 8
    "----."   // 9
};

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26];
    }
    return ""; // Return empty string for unsupported characters
}

// Function to convert input text to Morse code
void textToMorse(const char* input) {
    printf("Morse Code Representation:\n");
    for (int i = 0; input[i] != '\0'; ++i) {
        // Convert to uppercase if lowercase
        char c = input[i];
        if (c >= 'a' && c <= 'z') {
            c = c - 'a' + 'A';
        }
        
        const char* morse = charToMorse(c);
        // Skip unsupported characters
        if (morse[0] != '\0') {
            printf("%s ", morse);
        } else if (c == ' ') {
            printf("| "); // Using '|' to indicate space between words
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT];

    // Welcome message
    printf("Welcome to the Happy Morse Code Converter! 😊\n");
    printf("----------------------------------------\n");

    // Getting user input
    printf("Please enter the text you want to convert to Morse code (max %d characters):\n", MAX_INPUT - 1);
    
    // Using fgets to avoid buffer overflow
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character added by fgets
        input[strcspn(input, "\n")] = 0;

        // Convert and print Morse code
        textToMorse(input);
    } else {
        printf("Oops! It seems there was an issue reading your input. Please try again. 😊\n");
    }

    printf("----------------------------------------\n");
    printf("Thank you for using the Happy Morse Code Converter! 🌟\n");
    
    return 0;
}