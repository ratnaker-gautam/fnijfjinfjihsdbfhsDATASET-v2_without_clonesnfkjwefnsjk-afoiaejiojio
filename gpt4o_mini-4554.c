//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Morse Code representations for A-Z and 0-9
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
    "----."  // 9
};

const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to convert a single character to Morse code
const char* charToMorse(char c) {
    c = toupper(c); // Convert character to uppercase
    for (int i = 0; i < sizeof(alphabet) - 1; i++) {
        if (c == alphabet[i]) {
            return morseCode[i];
        }
    }
    return ""; // Empty string for unsupported characters
}

// Function to get user input
void getInput(char *buffer, size_t size) {
    printf("Enter a text to convert to Morse code: ");
    if (fgets(buffer, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to check and handle input length
void validateInputLength(const char *input) {
    if (strlen(input) >= MAX_LENGTH) {
        fprintf(stderr, "Input exceeded maximum allowable length.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to convert text to Morse code
void textToMorse(const char *input) {
    // Length validation before processing
    validateInputLength(input);

    for (size_t i = 0; i < strlen(input); i++) {
        char currentChar = input[i];

        // Check for newline character at the end and ignore it
        if (currentChar == '\n') {
            continue;
        }

        const char *morseChar = charToMorse(currentChar);
        if (strlen(morseChar) > 0) {
            printf("%s ", morseChar);
        } else {
            fprintf(stderr, "Warning: Character '%c' cannot be converted to Morse code.\n", currentChar);
        }
    }
    printf("\n"); // New line at the end for clarity
}

int main() {
    char input[MAX_LENGTH];
    memset(input, 0, sizeof(input)); // Ensure the buffer is empty

    // Get user input
    getInput(input, sizeof(input));
    
    // Convert input text to Morse code
    textToMorse(input);

    return 0;
}