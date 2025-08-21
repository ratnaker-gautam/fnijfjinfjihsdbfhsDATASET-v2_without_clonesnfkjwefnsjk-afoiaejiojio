//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 256

// Morse code representation for each character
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

// Mapping for Morse code numbers
const char *morseCodeNumbers[] = {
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

// Function prototypes
void convertToMorse(const char *input);
void printMorse(char c);

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Enter text (max %d characters): ", MAX_INPUT_LENGTH - 1);
    
    // Read user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        printf("\nMorse Code Equivalent:\n");
        convertToMorse(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

void convertToMorse(const char *input) {
    // Loop through each character in the input
    for (int i = 0; input[i] != '\0'; i++) {
        char c = input[i];

        // Convert to uppercase for uniformity
        if (c >= 'a' && c <= 'z') {
            c -= 32; // Convert lowercase to uppercase
        }

        // Print Morse code for the character
        if (c >= 'A' && c <= 'Z') {
            printMorse(c);
        } else if (c >= '0' && c <= '9') {
            printMorse(c);
        } else if (c == ' ') {
            printf("   "); // Morse code for space
        } else {
            printf("   "); // For unsupported characters, add space
        }
    }
    printf("\n");
}

void printMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        printf("%s ", morseCode[c - 'A']);
    } else if (c >= '0' && c <= '9') {
        printf("%s ", morseCodeNumbers[c - '0']);
    }
}