//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MORSE_CODE_LENGTH 5

// Struct to hold the Morse code representation
typedef struct {
    char character;
    char *morse;
} MorseCode;

// Morse code table for A-Z, 0-9 and basic punctuation
MorseCode morseTable[] = {
    {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},  {'E', "."},
    {'F', "..-."}, {'G', "--."},   {'H', "...."}, {'I', ".."},   {'J', ".---"},
    {'K', "-.-"},  {'L', ".-.."}, {'M', "--"},   {'N', "-."},   {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"},
    {'U', "..-"},  {'V', "...-"}, {'W', ".--"},  {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
    {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
    {'0', "-----"}, {',', "--..--"}, {'.', ".-.-.-"}, {'?', "..--.."}, {' ', " / "}
};

int morseTableSize = sizeof(morseTable) / sizeof(MorseCode);

// Function to convert a single character to Morse code
char* charToMorse(char ch) {
    ch = toupper(ch); // Convert char to uppercase
    for (int i = 0; i < morseTableSize; i++) {
        if (morseTable[i].character == ch) {
            return morseTable[i].morse;
        }
    }
    return NULL; // Return NULL if character not found
}

// Function to convert a given string to Morse code
void textToMorse(const char *text, char *morseCode) {
    morseCode[0] = '\0'; // Initialize morseCode string
    for (int i = 0; text[i] != '\0'; i++) {
        char *morseChar = charToMorse(text[i]);
        if (morseChar) {
            strcat(morseCode, morseChar); // Append Morse code
            strcat(morseCode, " "); // Add a space between Morse characters
        }
    }
}

// Function to display the Morse code
void displayMorseCode(const char *morseCode) {
    printf("Morse Code: %s\n", morseCode);
}

// Function to prompt user input
void promptUserInput(char *inputBuffer) {
    printf("Enter text to convert to Morse code: ");
    fgets(inputBuffer, MAX_INPUT, stdin);
    inputBuffer[strcspn(inputBuffer, "\n")] = 0; // Remove newline character
}

// Main function to tie everything together
int main() {
    char inputText[MAX_INPUT];
    char morseCode[MAX_INPUT * MORSE_CODE_LENGTH]; // Estimate size needed

    promptUserInput(inputText);
    textToMorse(inputText, morseCode);
    displayMorseCode(morseCode);

    return 0;
}