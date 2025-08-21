//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Morse code mapping for characters A-Z and 0-9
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

// Function to convert a character to Morse Code
void charToMorse(char c, char *output) {
    if (isalpha(c)) {
        c = toupper(c);
        strcpy(output, morseCode[c - 'A']);
    } else if (isdigit(c)) {
        strcpy(output, morseCode[c - '0' + 26]);
    } else {
        strcpy(output, " "); // Space for invalid chars
    }
}

// Function to convert a string to Morse Code
void stringToMorse(const char *input, char *output) {
    char morseChar[10]; // Buffer for single Morse char
    char result[MAX_LENGTH] = ""; // Result buffer
    for (size_t i = 0; i < strlen(input); i++) {
        charToMorse(input[i], morseChar);
        strcat(result, morseChar);
        strcat(result, " "); // Add space between Morse characters
    }
    strcpy(output, result);
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 2]; // Output buffer for Morse code
    
    printf("Welcome to the Morse Code Converter!\n");
    printf("Enter a string to convert to Morse code (max %d characters):\n", MAX_LENGTH);
    
    // Read user input
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Convert to Morse code
    stringToMorse(input, output);
    
    // Display the Morse code
    printf("Morse Code: %s\n", output);
    
    return 0;
}