//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: safe
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 256

// Morse Code mapping for letters and numbers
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
    "--.."  // Z
};

// Mapping digits to Morse Code
const char *morseDigits[] = {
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

void printMorseCode(const char *text) {
    int i;
    for (i = 0; i < strlen(text); i++) {
        char c = toupper(text[i]);

        // Check for letters A-Z
        if (c >= 'A' && c <= 'Z') {
            printf("%s ", morseCode[c - 'A']);
        }
        // Check for digits 0-9
        else if (c >= '0' && c <= '9') {
            printf("%s ", morseDigits[c - '0']);
        }
        // Space handling
        else if (c == ' ') {
            printf("/ "); // Use slash for space between words
        }
        // Ignore unsupported characters
        else {
            printf("? "); // Unknown characters represented as '?'
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_TEXT_LENGTH];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter the text you want to convert (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    
    // Input loop
    while (1) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) {
            printf("Error reading input. Please try again.\n");
            continue;
        }

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Check if input is empty
        if (strlen(input) == 0) {
            printf("No text entered. Please input some text.\n");
            continue;
        }

        // Print the converted Morse code
        printf("Morse Code:\n");
        printMorseCode(input);
        
        // Ask for another input to continue or exit
        printf("Do you want to convert another text? (yes/no): ");
        char response[4];
        fgets(response, sizeof(response), stdin);
        if (strncmp(response, "no", 2) == 0) {
            printf("Exiting the converter. Goodbye!\n");
            break;
        }
    }

    return 0;
}