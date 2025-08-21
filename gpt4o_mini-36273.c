//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Morse code representation for each letter and digit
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
    "--..",  // Z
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

// Function to convert the input text to Morse code
void textToMorse(const char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        char ch = toupper(text[i]);

        // Check if char is alphabet or digit
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morseCode[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            printf("%s ", morseCode[ch - '0' + 26]);
        } else if (ch == ' ') {
            printf("/ "); // Represent space with a slash
        } else {
            printf("? "); // Unknown character representation
        }
    }
    printf("\n");
}

// Function to read user input
void getInput(char *buffer, int length) {
    printf("Enter text to convert to Morse code: ");
    if (fgets(buffer, length, stdin)) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove the newline character
    }
}

// Main program execution
int main() {
    char input[256];

    while (1) {
        getInput(input, sizeof(input));
        
        // Exit on "exit" command
        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the Morse code converter. Goodbye!\n");
            break;
        }

        printf("Morse code for '%s': ", input);
        textToMorse(input);
    }

    return 0;
}