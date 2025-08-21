//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Morse code representations for A-Z and 0-9
const char *morseCodeMap[] = {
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

// Function declarations
void printMorseCode(const char *input);
void toUpperCase(char *str);

int main() {
    char input[255]; // Buffer for user input

    printf("Welcome to Morse Code Converter!\n");
    printf("Please enter a message (letters A-Z and digits 0-9):\n");
    
    // Taking input from user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;
        
        // Convert input to Morse code
        printMorseCode(input);
    } else {
        printf("Error reading input. Please try again.\n");
    }

    return 0;
}

// Function to print Morse code representation of the input string
void printMorseCode(const char *input) {
    toUpperCase((char *)input); // Convert input to uppercase for matching

    printf("Morse Code Representation:\n");
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = input[i];
        if (ch >= 'A' && ch <= 'Z') {
            // Print corresponding Morse code
            printf("%c: %s\n", ch, morseCodeMap[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            // Print corresponding Morse code for digits
            printf("%c: %s\n", ch, morseCodeMap[ch - '0' + 26]);
        } else if (ch == ' ') {
            // Print space
            printf("Space\n");
        } else {
            printf("Character '%c' is not valid for Morse code.\n", ch);
        }
    }
}

// Function to convert a string to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}