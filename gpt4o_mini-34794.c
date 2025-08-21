//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Morse Code representation of each character
const char* morseCode[] = {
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

const char* morseDigits[] = {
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

// Function to convert a character to Morse Code
const char* charToMorse(char ch) {
    if (isalpha(ch)) {
        return morseCode[toupper(ch) - 'A'];
    } else if (isdigit(ch)) {
        return morseDigits[ch - '0'];
    }
    return ""; // Return an empty string for unsupported characters
}

// Function to convert text to Morse Code
void textToMorse(const char* input, char* output) {
    size_t inputLength = strlen(input);
    output[0] = '\0'; // Initialize output string

    for (size_t i = 0; i < inputLength; i++) {
        if (input[i] == ' ') {
            strcat(output, "  "); // Add space between words
        } else {
            const char* morse = charToMorse(input[i]);
            strcat(output, morse);
            strcat(output, " "); // Space between letters
        }
    }
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH * 5]; // More than enough space for Morse Code

    printf("Enter a string to convert to Morse code: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0; 

    textToMorse(input, output);
    printf("Morse Code: %s\n", output);
    
    return 0;
}