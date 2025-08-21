//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define Morse code mappings for A-Z and 0-9
// Each letter/number corresponds to its equivalent Morse code representation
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

char toUpper(char ch) {
    return (ch >= 'a' && ch <= 'z') ? ch - 32 : ch;
}

void convertToMorse(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = toUpper(input[i]);
        
        // Check for space and print a separator
        if (ch == ' ') {
            printf("/ ");
            continue;
        }

        // Check if the character is alphabet or digit
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morseCode[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            printf("%s ", morseCode[ch - '0' + 26]); // Offset for numbers
        } else {
            printf("? "); // For unsupported characters
        }
    }
}

int main() {
    char input[256];

    // Greeting message
    printf("Welcome to the Morse Code Conversion Program!\n");
    printf("Please enter a message to convert to Morse code (max 255 characters):\n");

    // User input
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character if present
    input[strcspn(input, "\n")] = 0;

    // Show converted Morse code
    printf("Morse Code: ");
    convertToMorse(input);
    printf("\n");

    return 0;
}