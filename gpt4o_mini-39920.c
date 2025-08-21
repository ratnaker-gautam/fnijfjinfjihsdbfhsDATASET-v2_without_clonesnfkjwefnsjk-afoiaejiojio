//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Morse code representation for A-Z and 0-9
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

// Function to convert text to Morse code
void textToMorse(const char *input, char *output) {
    output[0] = '\0'; // Initialize output string

    for (int i = 0; i < strlen(input); ++i) {
        char ch = toupper(input[i]);
        
        if (ch >= 'A' && ch <= 'Z') {
            strcat(output, morseCode[ch - 'A']);
            strcat(output, " "); // Space between Morse characters
        } else if (ch >= '0' && ch <= '9') {
            strcat(output, morseCode[ch - '0' + 26]); // Adjust index for digits
            strcat(output, " ");
        } else if (ch == ' ') {
            strcat(output, "/ "); // Slash for space between words
        }
    }
}

// Function to prompt user for input
void getUserInput(char *inputBuffer) {
    printf("Enter the text to convert to Morse code (max %d characters): ", MAX_INPUT_LENGTH);
    fgets(inputBuffer, MAX_INPUT_LENGTH, stdin);
    inputBuffer[strcspn(inputBuffer, "\n")] = 0; // Remove trailing newline
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];
    char morseOutput[MAX_INPUT_LENGTH * 6]; // Allocate enough space for output

    getUserInput(input);
    
    textToMorse(input, morseOutput);
    
    printf("\nMorse Code:\n%s\n", morseOutput);

    return 0;
}