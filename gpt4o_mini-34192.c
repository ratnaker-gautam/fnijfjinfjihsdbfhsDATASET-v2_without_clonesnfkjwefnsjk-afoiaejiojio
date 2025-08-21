//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LEN 256

// Morse Code representations for each character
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

// Corresponding character mappings
const char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to convert text to Morse code
void textToMorse(const char *inputText) {
    int i, j;
    for (i = 0; inputText[i] != '\0'; i++) {
        char ch = toupper(inputText[i]);

        // Check if the character is a letter or digit
        if (ch >= 'A' && ch <= 'Z') {
            j = ch - 'A'; // Index for letters
            printf("%s ", morseCode[j]);
        } else if (ch >= '0' && ch <= '9') {
            j = ch - '0' + 26; // Index for digits
            printf("%s ", morseCode[j]);
        } else if (ch == ' ') {
            printf("  "); // For space, two spaces in Morse
        } else {
            printf("? "); // For unsupported characters, print '?'
        }
    }
    printf("\n");
}

// Main function
int main() {
    char inputText[MAX_INPUT_LEN];

    printf("Welcome to the Brave Morse Code Converter!\n");
    printf("Enter text to convert (or type 'exit' to quit):\n");

    // Main loop for user input
    while (1) {
        // Get user input
        printf("> ");
        if (fgets(inputText, sizeof(inputText), stdin) != NULL) {
            // Remove newline character
            inputText[strcspn(inputText, "\n")] = 0;

            // Exit condition
            if (strcmp(inputText, "exit") == 0) {
                printf("Thank you for using the Morse Code Converter!\n");
                break;
            }

            // Convert to Morse code
            printf("Morse Code: ");
            textToMorse(inputText);
        } else {
            printf("Error reading input.\n");
            continue;
        }
    }

    return 0;
}