//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_MORSE_LENGTH 5

// Morse code representation
const char *morseCode[36] = {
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

// Function to convert a character to Morse code
void toMorseCode(char ch, char *output) {
    if (isalpha(ch)) {
        ch = toupper(ch);
        strcpy(output, morseCode[ch - 'A']);
    } else if (isdigit(ch)) {
        strcpy(output, morseCode[ch - '0' + 26]);
    } else {
        strcpy(output, ""); // Empty string for unsupported characters
    }
}

// Function to convert a line of text to Morse code
void convertToMorse(const char *input, char *output) {
    char morse[MAX_LINE_LENGTH] = "";
    char morseChar[MAX_MORSE_LENGTH + 1];

    for (size_t i = 0; i < strlen(input); i++) {
        toMorseCode(input[i], morseChar);
        if (strlen(morseChar) > 0) {
            strcat(morse, morseChar);
            strcat(morse, " "); // space between Morse code symbols
        }
    }
    // Remove trailing space
    if (strlen(morse) > 0) {
        morse[strlen(morse) - 1] = '\0';
    }
    strcpy(output, morse);
}

// Function to handle user input and print Morse code
void handleUserInput() {
    char input[MAX_LINE_LENGTH];
    char morseOutput[MAX_LINE_LENGTH * (MAX_MORSE_LENGTH + 1)];
    
    printf("Enter the text to convert to Morse code (type 'exit' to end):\n");
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Check for exit command
        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;
        
        convertToMorse(input, morseOutput);
        
        printf("Morse Code: %s\n", morseOutput);
    }
}

int main() {
    handleUserInput();
    return 0;
}