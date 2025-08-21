//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define MORSE_CODE_LENGTH 36

// Morse code definitions for alphabet and numbers
const char *morseCode[MORSE_CODE_LENGTH] = {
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
};

// Helper function to convert a character to Morse code
const char *charToMorse(char ch) {
    if (isalpha(ch)) {
        return morseCode[toupper(ch) - 'A'];
    } else if (isdigit(ch)) {
        return morseCode[26 + (ch - '0')];
    } else {
        return ""; // Return an empty string for unsupported characters
    }
}

// Function to convert a text input to Morse code
void convertTextToMorse(const char *input, char *output) {
    output[0] = '\0'; // Initialize the output string
    size_t len = strlen(input);
    for (size_t i = 0; i < len; i++) {
        const char *morseChar = charToMorse(input[i]);
        if (morseChar[0] != '\0') {
            strcat(output, morseChar);
            strcat(output, " "); // Separate Morse characters with a space
        } else {
            strcat(output, "/ "); // Use '/' for unsupported characters
        }
    }
}

// Main function to read input and perform conversion
int main() {
    char input[MAX_INPUT_LENGTH];
    char morseOutput[MAX_INPUT_LENGTH * 5]; // To hold Morse output, max length estimated

    printf("=== Text to Morse Code Converter ===\n");
    printf("Enter your text (max %d characters): ", MAX_INPUT_LENGTH-1);
    fgets(input, sizeof(input), stdin);
  
    // Strip newline character from input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Convert input text to Morse code
    convertTextToMorse(input, morseOutput);

    // Display the result
    printf("Morse Code Output:\n%s\n", morseOutput);
    return 0;
}