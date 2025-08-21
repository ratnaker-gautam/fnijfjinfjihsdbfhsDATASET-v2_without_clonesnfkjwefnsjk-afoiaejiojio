//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define MAX_MORSE_CODE_LENGTH 500

// Morse code mappings for characters
const char *morseCode[] = {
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
    "--.."   // Z
};

// Function to convert character to Morse code
const char* charToMorse(char c) {
    if (isalpha(c)) {
        // Convert to uppercase
        c = toupper(c);
        return morseCode[c - 'A'];
    }
    // Handle space
    if (c == ' ') {
        return " "; // Return a space for separation
    }
    return ""; // Return empty for unsupported characters
}

// Function to convert input text to Morse code
void textToMorse(const char *input, char *output) {
    output[0] = '\0'; // Initialize the output string
    
    // Loop through each character in the input
    for (size_t i = 0; i < strlen(input); i++) {
        const char *morse = charToMorse(input[i]);
        if (morse[0] != '\0') {
            // Append Morse code to output
            strcat(output, morse);
            strcat(output, " "); // add space after each Morse code
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_MORSE_CODE_LENGTH];

    printf("Welcome to Morse Code Converter!\n");
    printf("Please enter the text to convert to Morse code (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    
    // Get user input
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove trailing newline character if exists
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }
        
        // Convert text to Morse code
        textToMorse(input, output);

        // Print the result
        printf("Morse Code:\n%s\n", output);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}