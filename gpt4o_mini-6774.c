//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Define Morse code representation for each letter and digit
const char* morseCode[36] = {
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

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    if (isalpha(c)) {
        return morseCode[toupper(c) - 'A']; // Convert A-Z
    } else if (isdigit(c)) {
        return morseCode[c - '0' + 26]; // Convert 0-9
    } else {
        return ""; // Return empty for unsupported characters
    }
}

// Main function to convert text input to Morse code
int main() {
    char input[256];
    printf("Enter text to convert to Morse Code (max 255 characters):\n");
    fgets(input, sizeof(input), stdin);

    // Process each character in the input
    printf("Morse Code Representation:\n");
    for (int i = 0; i < strlen(input); i++) {
        char c = input[i];
        const char* morse = charToMorse(c);
        
        if (morse[0] != '\0') {
            printf("%s ", morse); // Print Morse code followed by space
        } else if (c == ' ') {
            printf("/ "); // Represent space in text
        }
    }
    printf("\n"); // End the output with a new line
    return 0;
}