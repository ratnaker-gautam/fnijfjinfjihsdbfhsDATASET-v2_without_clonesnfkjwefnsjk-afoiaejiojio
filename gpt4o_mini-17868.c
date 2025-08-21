//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Morse code mapping for A-Z and 0-9
const char* morseCode[] = {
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

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26];
    } else if (c == ' ') {
        return " "; // Space
    } else {
        return ""; // Undefined character
    }
}

// Function to convert text to Morse code
void textToMorse(const char* text) {
    while (*text) {
        char upperChar = toupper(*text);
        const char* morse = charToMorse(upperChar);
        printf("%s ", morse); // Print Morse code for the character
        text++;
    }
    printf("\n");
}

int main() {
    char inputText[256];

    // User input
    printf("Enter text to convert to Morse Code: ");
    fgets(inputText, sizeof(inputText), stdin);

    // Strip newline character from input, if present
    inputText[strcspn(inputText, "\n")] = 0;

    // Process the text to Morse code
    printf("Morse Code: ");
    textToMorse(inputText);

    return 0;
}