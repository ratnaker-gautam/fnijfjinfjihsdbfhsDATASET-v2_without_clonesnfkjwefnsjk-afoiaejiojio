//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define MAX_MORSE_LENGTH 300

// Morse code dictionary
const char *morseCodeMap[36] = {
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
    "----."  // 9
};

// Function to convert a character to Morse code
const char *charToMorse(char c) {
    if (isalpha(c)) {
        return morseCodeMap[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCodeMap[c - '0' + 26];
    } else {
        return " "; // Space for unrecognized characters
    }
}

// Function to convert a string to Morse code
void stringToMorse(const char *input, char *output) {
    output[0] = '\0'; // Initialize output string
    for (int i = 0; input[i] != '\0'; i++) {
        const char *morse = charToMorse(input[i]);
        strcat(output, morse);
        strcat(output, " "); // Space between Morse codes
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char morseOutput[MAX_MORSE_LENGTH];

    printf("Welcome to the Morse Code Converter!\n");
    printf("Enter a string to convert to Morse code (max 99 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Convert input string to Morse code
    stringToMorse(input, morseOutput);

    // Display the converted Morse code
    printf("Morse Code Output: %s\n", morseOutput);

    return 0;
}