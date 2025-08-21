//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Morse code representation for letters and digits
const char *morseCode[] = {
    ".-",     // A
    "-...",   // B
    "-.-.",   // C
    "-..",    // D
    ".",      // E
    "..-.",   // F
    "--.",    // G
    "....",   // H
    "..",     // I
    ".---",   // J
    "-.-",    // K
    ".-..",   // L
    "--",     // M
    "-.",     // N
    "---",    // O
    ".--.",   // P
    "--.-",   // Q
    ".-.",    // R
    "...",    // S
    "-",      // T
    "..-",    // U
    "...-",   // V
    ".--",    // W
    "-..-",   // X
    "-.--",   // Y
    "--..",   // Z
    "-----",   // 0
    ".----",   // 1
    "..---",   // 2
    "...--",   // 3
    "....-",   // 4
    ".....",   // 5
    "-....",   // 6
    "--...",   // 7
    "---..",   // 8
    "----."    // 9
};

// Function to convert a character to its Morse code equivalent
const char* charToMorse(char c) {
    if (isalpha(c)) {
        return morseCode[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCode[c - '0' + 26];
    } else {
        return ""; // Return empty for unsupported characters
    }
}

// Function to convert a string into Morse code
void textToMorse(const char *text) {
    int length = strlen(text);
    
    for (int i = 0; i < length; i++) {
        const char* morseChar = charToMorse(text[i]);
        if (strlen(morseChar) > 0) {
            printf("%s ", morseChar);
        }
    }
    printf("\n");
}

int main() {
    char input[256];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter a text (only letters and numbers supported):\n");
    
    // Read user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input if present
        input[strcspn(input, "\n")] = 0;
        
        printf("Morse Code: ");
        textToMorse(input); // Convert input text to Morse code
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}