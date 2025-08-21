//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MORSE_CODE_LENGTH 36

// Structure to hold the mapping of characters to Morse code
typedef struct {
    char character;
    const char *code;
} MorseCode;

// Function to initialize the Morse code dictionary
void initializeMorseCode(MorseCode *morseTable) {
    const char *morseCodes[MORSE_CODE_LENGTH] = {
        ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
        "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
        "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
        "-----", ".----", "..---", "...--", "....-", 
        ".....", "-....", "--...", "---..", "----."  // 0-9
    };
    
    char characters[MORSE_CODE_LENGTH] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    for (int i = 0; i < MORSE_CODE_LENGTH; i++) {
        morseTable[i].character = characters[i];
        morseTable[i].code = morseCodes[i];
    }
}

// Function to convert a single character to Morse code
const char* charToMorse(MorseCode *morseTable, char c) {
    c = toupper(c); // Convert to uppercase for uniformity
    for (int i = 0; i < MORSE_CODE_LENGTH; i++) {
        if (morseTable[i].character == c) {
            return morseTable[i].code;
        }
    }
    return NULL; // Character not found in Morse code
}

// Function to convert text to Morse code
void textToMorse(const char *text) {
    MorseCode morseTable[MORSE_CODE_LENGTH];
    initializeMorseCode(morseTable);

    printf("Morse Code Translation:\n");
    for (int i = 0; i < strlen(text); i++) {
        char c = text[i];
        if (c == ' ') {
            printf("/ "); // Use '/' to denote spaces
        } else {
            const char *morseCode = charToMorse(morseTable, c);
            if (morseCode != NULL) {
                printf("%s ", morseCode);
            } else {
                printf("? "); // Unknown character
            }
        }
    }
    printf("\n");
}

// Function to gather input from the user
void gatherInput() {
    char input[256];
    printf("Enter text to convert to Morse code (Max 255 characters): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character
    textToMorse(input);
}

int main() {
    gatherInput();
    return 0;
}