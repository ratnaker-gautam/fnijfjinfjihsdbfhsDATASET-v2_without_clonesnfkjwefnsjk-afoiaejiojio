//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 256

// Morse code representations for characters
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
    "--..", // Z
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----.", // 9
    "/",     // Space
    ".-.-.-", // Period
    "--..--", // Comma
    "..--..", // Question mark
    "-....-", // Hyphen
    ".----.", // Apostrophe
    "-..-.",  // Slash
    "-.--.",  // Left parenthesis
    "-.--.-", // Right parenthesis
};

const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 /.,'-";

// Function to convert text to Morse code
void textToMorse(const char *text) {
    for (size_t i = 0; i < strlen(text); i++) {
        char currentChar = toupper(text[i]);
        const char *morseChar = NULL;

        // Find corresponding Morse code for the current character
        for (size_t j = 0; j < sizeof(chars) - 1; j++) {
            if (currentChar == chars[j]) {
                morseChar = morseCode[j];
                break;
            }
        }

        // If valid Morse code found, print it
        if (morseChar) {
            printf("%s ", morseChar);
        } else {
            fprintf(stderr, "Warning: Character '%c' is not valid for Morse code conversion.\n", currentChar);
        }
    }
    printf("\n");
}

int main() {
    char inputText[MAX_TEXT_LENGTH];

    printf("Welcome to the Text to Morse Code Conversion Program!\n");
    printf("Please enter text (max %d characters): ", MAX_TEXT_LENGTH - 1);
    
    if (fgets(inputText, sizeof(inputText), stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(inputText);
        if (len > 0 && inputText[len - 1] == '\n') {
            inputText[len - 1] = '\0';
        }

        printf("Converting: \"%s\" to Morse Code...\n", inputText);
        textToMorse(inputText);
    } else {
        fprintf(stderr, "Error: Failed to read input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}