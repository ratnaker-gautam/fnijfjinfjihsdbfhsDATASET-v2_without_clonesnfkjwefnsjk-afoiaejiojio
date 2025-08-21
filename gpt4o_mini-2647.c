//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: puzzling
#include <stdio.h>
#include <string.h>

// A dance of dots and dashes - Morse Code definition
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
};

// The alphabet soup - aligns letters to their Morse counterparts
char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// To hold the art of each character
void textToMorse(const char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        char ch = text[i];
        // The great transformation - from character to Morse
        if (ch >= 'A' && ch <= 'Z') { // Capital Letters
            printf("%s ", morseCode[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') { // Digits
            printf("%s ", morseCode[ch - '0' + 26]);
        } else if (ch == ' ') { // The magical space
            printf("/ "); // Space in Morse code
        } else {
            printf("? "); // Unknown characters
        }
    }
    printf("\n");
}

// The gathering - the entry point of our journey
int main() {
    char inputText[256]; // A vessel for user input

    printf("Enter text to convert to Morse code:\n");
    // The art of gathering
    fgets(inputText, sizeof(inputText), stdin);
    
    // Stroke of brilliance - convert to uppercase for uniform mapping
    for (int i = 0; inputText[i]; i++) {
        inputText[i] = toupper(inputText[i]);
    }

    // The grand presentation:
    printf("Morse Code Translation:\n");
    textToMorse(inputText); // The call to action!

    return 0;
}