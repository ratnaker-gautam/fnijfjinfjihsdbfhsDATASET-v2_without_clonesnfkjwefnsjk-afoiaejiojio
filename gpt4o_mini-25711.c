//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 256

// Morse code character representations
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

// Function prototypes
void convertToMorse(char *input);
void printMorse(char c);
void cleanInput(char *input);

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Enter text (max %d characters). Type 'exit' to quit.\n", MAX_INPUT - 1);

    while (1) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) {
            break; // Exit on failure
        }
        cleanInput(input); // Clean the input string

        if (strcmp(input, "exit") == 0) {
            break; // Exit if user types 'exit'
        }

        convertToMorse(input);
    }

    printf("Goodbye!\n");
    return 0;
}

// Function to convert input text to Morse code
void convertToMorse(char *input) {
    printf("Morse Code: ");
    for (size_t i = 0; i < strlen(input); ++i) {
        char c = toupper(input[i]); // Convert to uppercase for mapping
        if (c >= 'A' && c <= 'Z') {
            printMorse(c);
        } else if (c == ' ') {
            printf("/ "); // Use '/' to represent space between words in Morse
        }
    }
    printf("\n"); // New line after completion
}

// Function to print Morse code for a character
void printMorse(char c) {
    int index = c - 'A'; // Find the index in Morse code array
    if (index >= 0 && index < 26) {
        printf("%s ", morseCode[index]); // Print Morse code
    }
}

// Function to remove trailing newline from user input
void cleanInput(char *input) {
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0'; // Replace newline with null terminator
    }
}