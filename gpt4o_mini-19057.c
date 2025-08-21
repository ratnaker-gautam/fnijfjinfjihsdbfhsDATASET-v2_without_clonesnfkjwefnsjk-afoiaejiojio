//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Morse code representation for each letter and digit
const char *morseCode[] = {
    ".-",     // A
    "-...",   // B
    "-.-.",   // C
    "-..",    // D
    ".",      // E
    "..-.",   // F
    "--.",    // G
    "....",   // H
    "..",     // I
    ".---",   // J
    "-.-",    // K
    ".-..",   // L
    "--",     // M
    "-.",     // N
    "---",    // O
    ".--.",   // P
    "--.-",   // Q
    ".-.",    // R
    "...",    // S
    "-",      // T
    "..-",    // U
    "...-",   // V
    ".--",    // W
    "-..-",   // X
    "-.--",   // Y
    "--..",   // Z
    "-----",  // 0
    ".----",  // 1
    "..---",  // 2
    "...--",  // 3
    "....-",  // 4
    ".....",  // 5
    "-....",  // 6
    "--...",  // 7
    "---..",  // 8
    "----."   // 9
};

// Function to print the Morse code
void printMorse(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = toupper(input[i]);

        // Check if the character is an uppercase letter or digit
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morseCode[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            printf("%s ", morseCode[ch - '0' + 26]); // Adjust index for digits
        } else if (ch == ' ') {
            printf("/ "); // Space for word separation
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\n");
}

// Function to get user input with limit control
void getUserInput(char *input, int length) {
    printf("Enter text (max %d characters): ", length - 1);
    fgets(input, length, stdin);
    
    // Remove newline character if present
    size_t inputLen = strlen(input);
    if (inputLen > 0 && input[inputLen - 1] == '\n') {
        input[inputLen - 1] = '\0';
    }

    // Ensure input doesn't exceed length limit
    if (inputLen >= length) {
        input[length - 1] = '\0'; // Null terminate if overflow happens
    }
}

// Main function - entry point of the program
int main() {
    char input[MAX_INPUT_LENGTH];

    // Welcome Message
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("------------------------------------------------\n");
    
    // Get user input
    getUserInput(input, MAX_INPUT_LENGTH);
    
    // Print Morse code output
    printf("The Morse code for your input is:\n");
    printMorse(input);

    printf("------------------------------------------------\n");
    printf("Thank you for using the converter! Goodbye!\n");

    return 0;
}