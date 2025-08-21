//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256

// Morse code representation of each alphabet and digit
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
    ".-.",  // P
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
        return morseCode[26 + (c - '0')];
    } else if (c == ' ') {
        return " "; // space between words
    } else {
        return ""; // Unexpected character handling
    }
}

// Function to convert input string to Morse code
void textToMorse(const char *input, char *output) {
    size_t len = strlen(input);
    output[0] = '\0'; // Null-terminate the output
    
    for (size_t i = 0; i < len; i++) {
        const char *morseChar = charToMorse(input[i]);
        
        if (*morseChar != '\0') {
            strcat(output, morseChar);
            strcat(output, " "); // Add space between Morse characters
        }
    }
}

// Function to simulate futuristic display
void futuristicDisplay(const char *morse) {
    printf("\nFuturistic Morse Code Output:\n");
    for (size_t i = 0; i < strlen(morse); i++) {
        if (morse[i] == '.') {
            printf("\033[1;32m*\033[0m"); // Bright green for dot
        } else if (morse[i] == '-') {
            printf("\033[1;31m*\033[0m"); // Bright red for dash
        } else {
            printf(" "); // Space for gaps in Morse code
        }
        usleep(100000); // Sleep for a short duration for visual effect
    }
    printf("\n\n");
}

int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_INPUT_SIZE * 5]; // Assumes Morse code is roughly 5 times larger
    
    // Futuristic introduction
    printf("===========================================\n");
    printf("| Welcome to the Futuristic Morse Code    |\n");
    printf("| Converter!                               |\n");
    printf("| Your text will be transformed into       |\n");
    printf("| beams of light that interpret Morse code!|\n");
    printf("===========================================\n\n");

    // Input text
    printf("Enter your text (A-Z, 0-9, and space only): ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    // Making it uppercase for consistency
    for (size_t i = 0; input[i]; i++) {
        input[i] = toupper((unsigned char)input[i]);
    }

    // Convert text to Morse code
    textToMorse(input, output);
    
    // Display the Morse code
    printf("Input Text: %s", input);
    printf("Morse Code: %s\n", output);

    // Futuristic visual display
    futuristicDisplay(output);
    
    // Closing message
    printf("Thank you for using the Futuristic Morse Code Converter!\n");
    printf("===========================================\n");
    return 0;
}