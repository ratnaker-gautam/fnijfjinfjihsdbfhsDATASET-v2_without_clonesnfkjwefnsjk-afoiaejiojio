//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MORSE_CODE_LENGTH 36

// Structure to hold the Morse code mappings
typedef struct {
    char character;
    const char* morse;
} MorseCode;

// Initialize the Morse code alphabet
MorseCode morseCodes[MORSE_CODE_LENGTH] = {
    {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
    {'E', "."},    {'F', "..-."}, {'G', "--."},  {'H', "...."},
    {'I', ".."},   {'J', ".---"}, {'K', "-.-"},  {'L', ".-.."},
    {'M', "--"},   {'N', "-."},   {'O', "---"},  {'P', ".--."},
    {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"},
    {'U', "..-"},  {'V', "...-"}, {'W', ".--"},  {'X', "-..-"},
    {'Y', "-.--"}, {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."}, {' ', "/"},
};

// Function to convert a single character to Morse code
const char* charToMorse(char c) {
    c = toupper(c); // Convert to uppercase for uniformity
    for (int i = 0; i < MORSE_CODE_LENGTH; i++) {
        if (morseCodes[i].character == c) {
            return morseCodes[i].morse;
        }
    }
    return ""; // Return empty string if character not found
}

// Function to convert a string to Morse code
void stringToMorse(const char* input, char* output) {
    char morseBuffer[100]; // Temporary buffer for single Morse code
    output[0] = '\0'; // Initialize output string
    for (int i = 0; i < strlen(input); i++) {
        const char* morseChar = charToMorse(input[i]);
        if (morseChar[0] != '\0') { // If character found in Morse code
            strcat(output, morseChar);
            strcat(output, " "); // Add space after each Morse code
        }
    }
}

// Function to prompt for user input and display Morse code translation
void promptForInput() {
    char input[MAX_INPUT_LENGTH];
    char morseOutput[MAX_INPUT_LENGTH * 2]; // Allocate a larger buffer for Morse output

    printf("Enter text to convert to Morse code (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove newline character from fgets
    input[strcspn(input, "\n")] = '\0';

    stringToMorse(input, morseOutput);
    
    printf("Morse Code: %s\n", morseOutput);
}

// Function to display instructions and explanation
void displayInstructions() {
    printf("Welcome to the Morse Code Converter!\n");
    printf("This program converts text to Morse code.\n");
    printf("Each letter in Morse code is represented by dots (.) and dashes (-).\n");
    printf("Spaces between letters are represented by an additional space,\n");
    printf("while spaces between words are represented by a slash (/).\n");
    printf("Let's get started!\n");
}

int main() {
    displayInstructions();
    while (1) {
        promptForInput();
        printf("Would you like to convert another message? (y/n): ");
        char choice = getchar();
        getchar(); // Clear newline character from input buffer
        if (choice != 'y' && choice != 'Y') {
            break;
        }
    }
    printf("Thank you for using the Morse Code Converter. Goodbye!\n");
    return 0;
}