//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256
#define MORSE_CODE_MAX_LENGTH 6

// Define a structure for each character in the Morse code representation
typedef struct {
    char character;
    const char *morse_code;
} MorseCode;

// Function to initialize the Morse code mapping
void initializeMorseMapping(MorseCode *morseMapping) {
    const char *morseAlphabet[] = {
        ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
        "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
        "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
        "-----", ".----", "..---", "...--", "....-", 
        ".....", "-....", "--...", "---..", "----." // 0-9
    };
    char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    for (int i = 0; i < 36; i++) {
        morseMapping[i].character = letters[i];
        morseMapping[i].morse_code = morseAlphabet[i];
    }
}

// Function to convert text to Morse code
void textToMorse(const char *input, MorseCode *morseMapping, char *output) {
    char *current = output;

    for (size_t i = 0; i < strlen(input); i++) {
        char ch = input[i];
        if (ch == ' ') {
            *current++ = '/'; // Use '/' to denote space between words in Morse code
            *current++ = ' ';
            continue;
        }
        
        // Convert to uppercase
        if (ch >= 'a' && ch <= 'z') {
            ch -= 32; // Convert to uppercase
        }

        // Find Morse code equivalent
        for (int j = 0; j < 36; j++) {
            if (morseMapping[j].character == ch) {
                strcpy(current, morseMapping[j].morse_code);
                current += strlen(morseMapping[j].morse_code);
                *current++ = ' '; // Space between Morse letters
                break;
            }
        }
    }
    *current = '\0'; // Null-terminate the output string
}

int main() {
    MorseCode morseMapping[36]; // 26 letters + 10 digits
    initializeMorseMapping(morseMapping);

    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH * MORSE_CODE_MAX_LENGTH]; // Output may be longer than input

    printf("Enter text to convert to Morse code:\n");
    fgets(input, sizeof(input), stdin);

    // Remove a newline character if it is present
    input[strcspn(input, "\n")] = '\0';

    textToMorse(input, morseMapping, output);

    printf("Morse code representation:\n%s\n", output);

    return 0;
}