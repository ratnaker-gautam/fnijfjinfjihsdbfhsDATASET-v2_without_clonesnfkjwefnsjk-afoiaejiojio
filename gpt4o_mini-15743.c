//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Structure to hold the Morse code representation for each character
typedef struct {
    char character;
    const char* morse_code;
} MorseCode;

// Morse code mappings for A-Z and 0-9
MorseCode morseTable[] = {
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},
    {'E', "."},     {'F', "..-."},  {'G', "--."},   {'H', "...."},
    {'I', ".."},    {'J', ".---"},  {'K', "-.-"},   {'L', ".-.."},
    {'M', "--"},    {'N', "-."},    {'O', "---"},   {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."}
};

// Function to convert text to Morse code
void textToMorse(const char* text, char* morseOutput) {
    if (text == NULL || morseOutput == NULL) return;

    morseOutput[0] = '\0'; // Initialize the output string

    for (size_t i = 0; i < strlen(text); i++) {
        char c = toupper(text[i]); // Convert to uppercase
        if (c == ' ') {
            strcat(morseOutput, " / "); // Separate words with a slash
        } else {
            for (int j = 0; j < sizeof(morseTable) / sizeof(MorseCode); j++) {
                if (morseTable[j].character == c) {
                    strcat(morseOutput, morseTable[j].morse_code);
                    strcat(morseOutput, " "); // Add space between letters
                    break;
                }
            }
        }
    }
}

// Function to print the Morse code result
void printMorseCode(const char* morseCode) {
    printf("Morse Code: %s\n", morseCode);
}

// Main function
int main() {
    char inputText[MAX_LENGTH];
    char morseOutput[MAX_LENGTH * 3]; // Allocate enough space for output

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter your text (max %d characters):\n", MAX_LENGTH - 1);
    fgets(inputText, sizeof(inputText), stdin);

    // Strip newline character if present
    size_t len = strlen(inputText);
    if (len > 0 && inputText[len - 1] == '\n') {
        inputText[len - 1] = '\0';
    }

    // Convert text to Morse code
    textToMorse(inputText, morseOutput);

    // Print the resulting Morse code
    printMorseCode(morseOutput);

    printf("Thank you for using the converter. Goodbye!\n");
    return 0;
}