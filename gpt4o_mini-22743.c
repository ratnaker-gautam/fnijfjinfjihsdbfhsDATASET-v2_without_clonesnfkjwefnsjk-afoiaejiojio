//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 256

// Morse code representation of letters and digits
char* morseCode[] = {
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

// Function to get Morse code for a character
char* getMorse(char c) {
    if (isalpha(c)) {
        return morseCode[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCode[c - '0' + 26]; // Numbers start at index 26
    } else if (c == ' ') {
        return "/"; // Treat space as a separator
    } else {
        return ""; // Unrecognized character
    }
}

// Function to convert text to Morse code
void textToMorse(const char* text, char* morseOutput) {
    morseOutput[0] = '\0'; // Initialize output string

    for (int i = 0; text[i] != '\0'; i++) {
        char* morseChar = getMorse(text[i]);
        if (morseChar[0] != '\0') {
            strcat(morseOutput, morseChar);
            strcat(morseOutput, " "); // Space between Morse characters
        }
    }
}

// Function to read user input
void readMessage(char* buffer, size_t maxLength) {
    printf("Enter your message to convert to Morse code (max %zu characters): ", maxLength - 1);
    fgets(buffer, maxLength, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char morseOutput[MAX_MESSAGE_LENGTH * 5]; // Allocate space for Morse output (worst case)

    readMessage(message, sizeof(message));
    textToMorse(message, morseOutput);
    
    printf("\nOriginal Message: %s\n", message);
    printf("Morse Code: %s\n", morseOutput);

    return 0;
}