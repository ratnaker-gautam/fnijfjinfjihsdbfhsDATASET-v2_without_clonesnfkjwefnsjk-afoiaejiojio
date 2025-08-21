//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: safe
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Morse code mapping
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
    "----.", // 9
    NULL    // End of mappings
};

// Function to convert text to Morse code
void textToMorse(const char *text) {
    printf("Morse Code: ");
    for (size_t i = 0; i < strlen(text); i++) {
        char ch = toupper(text[i]);
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morseCode[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            printf("%s ", morseCode[ch - '0' + 26]); // Offset for numbers
        } else if (ch == ' ') {
            printf("/ "); // Space in Morse code
        }
    }
    printf("\n");
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Enter text to convert to Morse code (up to 99 characters): ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) > 0) {
            textToMorse(input);
        } else {
            printf("No input was provided.\n");
        }
    } else {
        printf("Error reading input. Please try again.\n");
    }

    return 0;
}