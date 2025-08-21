//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Morse code representation for A-Z and 0-9
const char *morseCode[] = {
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

const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to convert a text string to Morse Code
void textToMorse(const char *text) {
    printf("Morse Code:\n");
    
    for (int i = 0; text[i] != '\0'; i++) {
        char charUpper = toupper(text[i]); // Convert to uppercase for matching
        const char *morseChar = NULL;

        if (charUpper >= 'A' && charUpper <= 'Z') {
            morseChar = morseCode[charUpper - 'A'];
        } else if (charUpper >= '0' && charUpper <= '9') {
            morseChar = morseCode[26 + (charUpper - '0')];
        } else if (charUpper == ' ') {
            printf("  "); // Space in Morse code is represented by space here
            continue; // Skip to the next character
        } else {
            printf("Unrecognized character: %c\n", text[i]);
            continue; // Skip unrecognized characters
        }
        
        printf("%s ", morseChar);
    }
    
    printf("\n");
}

// Main function to execute the program
int main() {
    char inputText[256];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter your text (up to 255 characters, type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(inputText, sizeof(inputText), stdin);

        // Remove new line character if present
        inputText[strcspn(inputText, "\n")] = 0;

        // Check for exit command
        if (strcmp(inputText, "exit") == 0) {
            printf("Exiting the converter. Goodbye!\n");
            break;
        }

        // Convert and display Morse code
        textToMorse(inputText);
    }

    return 0;
}