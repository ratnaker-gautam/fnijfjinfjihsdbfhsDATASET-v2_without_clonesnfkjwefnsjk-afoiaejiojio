//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// The fair tale of Morse Code representation, a love affair of symbols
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
    "--.."   // Z
};

// A whisper of hope in an array of characters
void displayMorse(char *input) {
    printf("Herein lies the Morse code for thy words: \n");

    for (int i = 0; i < strlen(input); i++) {
        char ch = toupper(input[i]);
        if (ch >= 'A' && ch <= 'Z') {
            int index = ch - 'A';
            printf("%s ", morseCode[index]);
        } else if (ch == ' ') {
            printf("/ "); // Space in Morse code
        }
    }
    printf("\n");
}

// Love blooms in characters, dance through the letters
int main() {
    char input[256];
    printf("Enter a line of love as sweet as nectar: \n");
    fgets(input, sizeof(input), stdin);

    // Remove newline if present
    input[strcspn(input, "\n")] = 0;

    // The magic unfolds as we weave words to Morse
    displayMorse(input);

    return 0;
}