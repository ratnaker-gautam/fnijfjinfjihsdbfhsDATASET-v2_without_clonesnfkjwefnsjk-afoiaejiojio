//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 256

// Morse code mappings for A-Z and 0-9
const char* morseCodeMap[36] = {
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
const char* charToMorse(char c) {
    if (isalpha(c)) {
        return morseCodeMap[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCodeMap[c - '0' + 26]; // Map digits 0-9 to Morse
    } else {
        return ""; // Non-alphanumeric characters return empty
    }
}

// Function to convert input text to Morse code
void textToMorse(const char* text) {
    for (int i = 0; i < strlen(text); i++) {
        char c = text[i];
        const char* morse = charToMorse(c);
        
        if (strlen(morse) > 0) {
            printf("%s ", morse);
        } else if (c == ' ') {
            printf("  "); // Extra space for word separation
        }
    }
    printf("\n");
}

// Main function
int main() {
    char input[MAX_TEXT_LENGTH];

    printf("Morse Code Converter\n");
    printf("=====================\n");
    printf("Enter your text (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input, if present
        input[strcspn(input, "\n")] = 0;
        
        printf("Original Text: %s\n", input);
        printf("Morse Code: ");
        textToMorse(input);
    } else {
        printf("Error reading input!\n");
    }

    return 0;
}