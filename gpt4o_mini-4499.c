//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MORSE_CODE_UNIT_DURATION 100 // Duration of a dot in milliseconds
#define MAX_MESSAGE_LENGTH 256 // Maximum length of the message

// Morse Code representation for each character
const char* morseCodeLookup[36] = {
    ".-", "-...","-.-.", "-..", ".", "..-.","--.", "....", "..", ".---",
    "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

// Function to convert character to Morse code
const char* charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCodeLookup[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCodeLookup[26 + (c - '0')];
    }
    return NULL; // Return NULL for unsupported characters
}

// Function to play the Morse code sound (Stub)
void playMorseCodeSound(const char* morseCode) {
    for (int i = 0; morseCode[i] != '\0'; i++) {
        if (morseCode[i] == '.') {
            printf("Beep for dot (duration: %d ms)\n", MORSE_CODE_UNIT_DURATION);
        } else if (morseCode[i] == '-') {
            printf("Beep for dash (duration: %d ms)\n", MORSE_CODE_UNIT_DURATION * 3);
        }
        // Wait duration for each element
        printf("Wait for duration: %d ms between elements\n", MORSE_CODE_UNIT_DURATION);
    }
    // Wait duration for separating letters
    printf("Wait for duration: %d ms between letters\n", MORSE_CODE_UNIT_DURATION * 3);
}

// Function to convert message to Morse code
void convertMessageToMorse(const char* message) {
    printf("Converting message: %s to Morse code...\n", message);
    size_t len = strlen(message);
    for (size_t i = 0; i < len; i++) {
        char c = message[i];
        if (c == ' ') {
            // Space between words
            printf("Wait for duration: %d ms between words\n", MORSE_CODE_UNIT_DURATION * 7);
            continue;
        }
        const char* morseCode = charToMorse(c);
        if (morseCode) {
            printf("Character: %c --> Morse Code: %s\n", c, morseCode);
            playMorseCodeSound(morseCode);
        } else {
            printf("Unsupported character: %c ignored.\n", c);
        }
    }
}

// Function to read a message from the user
void readMessage(char* message, size_t size) {
    printf("Enter your message (up to %d characters): ", (int)size - 1);
    if (fgets(message, size, stdin) != NULL) {
        message[strcspn(message, "\n")] = 0; // Remove newline character
    }
}

// Main function
int main() {
    char message[MAX_MESSAGE_LENGTH];
    printf("Welcome to the Morse Code Converter!\n");
    
    // Reading user message
    readMessage(message, sizeof(message));
    
    // Converting to Morse code
    convertMessageToMorse(message);
    
    printf("Conversion completed.\n");
    return 0;
}