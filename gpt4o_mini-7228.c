//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Define Morse code mapping for letters and digits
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

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26];
    } else if (c == ' ') {
        return " "; // Space in Morse
    } else {
        return ""; // Invalid character
    }
}

// Function to convert input text to Morse code
void textToMorse(const char *input, char *output) {
    int i;
    int length = strlen(input);
    output[0] = '\0'; // Initialize output string

    for (i = 0; i < length; i++) {
        char c = toupper(input[i]);
        const char *morse = charToMorse(c);
        if (morse[0] != '\0') {
            strcat(output, morse);
            strcat(output, " "); // Add space between Morse code letters
        }
    }
}

// Function to read input from the user
void getUserInput(char *input) {
    printf("Enter text to convert to Morse code (max %d characters): ", MAX_LENGTH);
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character from input
}

// Function to print the Morse code output
void printMorse(const char *morseOutput) {
    printf("Morse Code: %s\n", morseOutput);
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char morseOutput[MAX_LENGTH * 5]; // Allocate enough space for Morse code

    getUserInput(input);
    textToMorse(input, morseOutput);
    printMorse(morseOutput);

    return 0;
}