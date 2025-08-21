//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100 

// Morse code representation for letters and numbers
const char* morseCode[] = {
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

// Function to convert a character to Morse code
const char* charToMorse(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return morseCode[ch - 'A'];
    } else if (ch >= '0' && ch <= '9') {
        return morseCode[26 + (ch - '0')]; // Map 0-9 after A-Z
    } else if (ch == ' ') {
        return " "; // Space
    }
    return ""; // Default return for unsupported characters
}

// Function to convert a string to Morse code
void textToMorse(const char* text, char* morseOutput) {
    morseOutput[0] = '\0'; // Initialize output string
    for (int i = 0; text[i] != '\0'; i++) {
        char upperChar = toupper(text[i]);
        const char* morse = charToMorse(upperChar);
        if (morse[0] != '\0') {
            strcat(morseOutput, morse);
            strcat(morseOutput, " "); // Add space between Morse letters
        }
    }
}

// Main function
int main() {
    char inputText[MAX_LENGTH];
    char morseOutput[MAX_LENGTH * 5]; // Allocate more space for Morse output

    printf("Enter text to convert to Morse code (max %d characters):\n", MAX_LENGTH - 1);
    fgets(inputText, MAX_LENGTH, stdin); // Read user input
    inputText[strcspn(inputText, "\n")] = '\0'; // Remove newline character

    // Convert text to Morse code
    textToMorse(inputText, morseOutput);

    // Output the converted Morse code
    printf("Morse code: %s\n", morseOutput);

    return 0;
}