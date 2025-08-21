//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 100
#define MAX_MORSE_LENGTH 600

// Morse code mapping for letters and digits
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
    "----.", // 9
    NULL    // End of the array
};

// Function to convert character to Morse code
const char *charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26];
    } else if (c == ' ') {
        return " "; // Space between words
    }
    return ""; // Returning empty for unsupported characters
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];
    char morseOutput[MAX_MORSE_LENGTH] = "";

    printf("Welcome to the C Morse Code Converter!\n");
    printf("Please enter a string to convert (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Trim newline character if present
    input[strcspn(input, "\n")] = 0;

    // Convert each character to Morse and store in output
    for (int i = 0; i < strlen(input); i++) {
        char c = toupper(input[i]); // Convert to uppercase for consistent mapping
        const char *morse = charToMorse(c);
        if (strcmp(morse, " ") == 0) {
            strcat(morseOutput, " / "); // Use / to separate words in Morse
        } else {
            strcat(morseOutput, morse);
            strcat(morseOutput, " ");
        }
    }

    // Output the Morse code
    printf("Morse Code Output:\n%s\n", morseOutput);
    
    return 0;
}