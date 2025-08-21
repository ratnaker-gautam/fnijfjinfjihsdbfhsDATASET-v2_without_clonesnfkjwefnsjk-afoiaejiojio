//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 256

// Morse code definitions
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

// Function to convert a single character to Morse code
void charToMorse(char c) {
    if (isalpha(c)) {
        // Convert to uppercase to match index
        c = toupper(c);
        int index = c - 'A';
        printf("%s ", morseCode[index]);
    } else if (isdigit(c)) {
        // Optional: Add Morse code for digits (0-9)
        switch (c) {
            case '0': printf("----- "); break;
            case '1': printf(".---- "); break;
            case '2': printf("..--- "); break;
            case '3': printf("...-- "); break;
            case '4': printf("....- "); break;
            case '5': printf("..... "); break;
            case '6': printf("-.... "); break;
            case '7': printf("--... "); break;
            case '8': printf("---.. "); break;
            case '9': printf("----. "); break;
        }
    } else if (c == ' ') {
        printf("/ "); // Use '/' as a separator for spaces
    }
}

// Function to convert message to Morse code
void messageToMorse(const char *message) {
    for (int i = 0; message[i] != '\0'; i++) {
        charToMorse(message[i]);
    }
    printf("\n");
}

// Main function to interact with the user
int main() {
    char message[MAX_MESSAGE_LENGTH];

    printf("Welcome to the Morse Code Translator!\n");
    printf("Type your message and press Enter (max %d characters):\n", MAX_MESSAGE_LENGTH - 1);
    fgets(message, sizeof(message), stdin);

    // Remove trailing newline character added by fgets
    message[strcspn(message, "\n")] = 0;

    printf("Converting your message to Morse code...\n");
    messageToMorse(message);

    printf("Thank you for using the Morse Code Translator! Come again soon!\n");
    return 0;
}