//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: retro
#include <stdio.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define MORSE_CODE_LENGTH 5

// Morse code mappings
const char* morse_code[] = {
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
    ".",    // L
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

// Function to convert characters to Morse Code
void charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        printf("%s ", morse_code[c - 'A']);
    } else if (c >= '0' && c <= '9') {
        printf("%s ", morse_code[26 + (c - '0')]);
    } else if (c == ' ') {
        printf("/ "); // Separator for words
    } else {
        printf("? "); // Unknown characters
    }
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];

    printf("====== Retro Morse Code Converter ======\n");
    printf("Enter text to convert to Morse Code: \n");

    // Get input from user
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from the input if present
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (int i = 0; input[i]; i++) {
        input[i] = toupper(input[i]);
    }

    printf("\nMorse Code: ");
    
    // Convert each character to Morse Code
    for (int i = 0; i < strlen(input); i++) {
        charToMorse(input[i]);
    }
    
    printf("\n========================================\n");
    
    return 0;
}