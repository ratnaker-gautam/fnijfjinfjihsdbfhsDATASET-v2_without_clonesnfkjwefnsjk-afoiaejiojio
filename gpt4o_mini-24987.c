//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Morse code definitions
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

char encodeCharToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= 'a' && c <= 'z') {
        return morseCode[c - 'a'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26];
    } else {
        // Unsupported character will return NULL
        return NULL;
    }
}

void convertTextToMorse(char *inputText, char *outputMorse) {
    char *morseChar;
    char *outputPtr = outputMorse;

    for (int i = 0; inputText[i] != '\0'; ++i) {
        char c = inputText[i];
        morseChar = encodeCharToMorse(c);
        if (morseChar != NULL) {
            // Copy morse code to output and add a space
            while (*morseChar) {
                *outputPtr++ = *morseChar++;
            }
            *outputPtr++ = ' '; // Space between letters
        } else if (c == ' ') {
            *outputPtr++ = '/'; // Use '/' for spaces between words
            *outputPtr++ = ' ';
        }
    }
    *outputPtr = '\0'; // Null-terminate the Morse output
}

void displayOutput(char *morseCode) {
    printf("Morse Code: %s\n", morseCode);
}

int main() {
    char inputText[MAX_LENGTH];
    char outputMorse[MAX_LENGTH * 5]; // Safe margin for morse code length

    printf("Enter the text to convert to Morse code: ");
    if (fgets(inputText, MAX_LENGTH, stdin) != NULL) {
        inputText[strcspn(inputText, "\n")] = 0; // Remove newline character
        convertTextToMorse(inputText, outputMorse);
        displayOutput(outputMorse);
    } else {
        printf("Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}