//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Morse code representations for each character
const char *morseCode[] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-.", // F
    "--.",  // G
    "....", // H
    "..",   // I
    ".---", // J
    "-.-",  // K
    ".-..", // L
    "--",   // M
    "-.",   // N
    "---",  // O
    ".--.", // P
    "--.-", // Q
    ".-.",  // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--.."  // Z
};

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= 'a' && c <= 'z') {
        return morseCode[c - 'a'];
    }
    if (c == ' ') {
        return " "; // Keep a space for readability
    }
    return ""; // For any character not in A-Z
}

// Function to convert a string of text to Morse code
void textToMorse(const char* text) {
    printf("\nMorse Code:\n");
    for (int i = 0; text[i] != '\0'; ++i) {
        const char *morse = charToMorse(text[i]);
        if (strlen(morse) > 0) {
            printf("%s ", morse);
        }
    }
    printf("\n\nPeaceful conversion complete!\n");
}

// Main function to take user input and execute the program
int main() {
    char inputText[256];

    printf("Welcome to the peaceful Text to Morse Code Converter.\n");
    printf("Please enter the text you wish to convert (max 255 characters):\n");
    
    // Read user input
    if (fgets(inputText, sizeof(inputText), stdin) != NULL) {
        // Remove newline character if present
        inputText[strcspn(inputText, "\n")] = '\0';

        // Convert input text to Morse
        textToMorse(inputText);
    } else {
        printf("Error reading input. Let's keep the peace and try again.\n");
    }

    return 0;
}