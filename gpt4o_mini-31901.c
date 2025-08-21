//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: decentralized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Morse code representation for letters and digits
char *morseCode[] = {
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

// A mapping from characters to their Morse code equivalent
typedef struct {
    char character;
    char *morse;
} MorseMapping;

// Filling the MorseMapping structure
MorseMapping morseMappings[36];

void initializeMappings() {
    for (char c = 'A'; c <= 'Z'; c++) {
        morseMappings[c - 'A'].character = c;
        morseMappings[c - 'A'].morse = morseCode[c - 'A'];
    }
    for (int i = 0; i < 10; i++) {
        morseMappings[i + 26].character = '0' + i;
        morseMappings[i + 26].morse = morseCode[26 + i];
    }
}

char* getMorse(char character) {
    character = toupper(character);
    for (int i = 0; i < 36; i++) {
        if (morseMappings[i].character == character) {
            return morseMappings[i].morse;
        }
    }
    return NULL; // return NULL if character not found in mapping
}

void convertToMorse(const char *input, char *output) {
    output[0] = '\0'; // Initialize the output string
    for (size_t i = 0; i < strlen(input); i++) {
        char *morseChar = getMorse(input[i]);
        if (morseChar != NULL) {
            strcat(output, morseChar);
            strcat(output, " "); // Space between morse code characters
        } else if (input[i] == ' ') {
            strcat(output, "/ "); // Slash for space between words
        }
    }
}

int main() {
    initializeMappings();

    char input[256];
    char output[1024];

    printf("Enter a string to convert to Morse code:\n");
    fgets(input, sizeof(input), stdin);
    
    // Removing newline character if present
    input[strcspn(input, "\n")] = 0;

    convertToMorse(input, output);

    printf("Morse Code: \n%s\n", output);

    return 0;
}