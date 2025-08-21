//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Defining the Morse code representation for each letter and digit
#define ALPHA_NUM_SIZE 36
const char* morseCode[ALPHA_NUM_SIZE] = {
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

// Function to convert a single character into Morse code
const char* charToMorse(char c) {
    if (isalpha(c)) {
        // Convert to uppercase and find index
        return morseCode[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        // Find index for digits
        return morseCode[26 + (c - '0')];
    }
    return ""; // Return empty for unsupported characters
}

// Function to convert a string to Morse code
void stringToMorse(const char* input) {
    int length = strlen(input);
    printf("Morse Code: ");
    for (int i = 0; i < length; i++) {
        const char* morse = charToMorse(input[i]);
        if (*morse != '\0') {
            printf("%s ", morse);
        } else {
            printf("/ "); // Use '/' to indicate unsupported characters
        }
    }
    printf("\n");
}

// Main function
int main() {
    char input[256]; // Buffer to hold user input
    int running = 1; // Control for the loop

    printf("Welcome to the Morse Code Converter!\n");
    printf("Input text to convert to Morse code (type 'exit' to quit):\n");

    while (running) {
        printf("Enter text: ");
        fgets(input, sizeof(input), stdin);

        // Remove the newline character
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the Morse Code Converter. Goodbye!\n");
            running = 0;
        } else {
            stringToMorse(input);
        }
    }

    return 0;
}