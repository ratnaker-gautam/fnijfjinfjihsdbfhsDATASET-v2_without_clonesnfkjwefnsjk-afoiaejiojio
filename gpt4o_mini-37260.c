//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: distributed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000

// Morse code representation of each character
struct MorseCode {
    char character;
    const char *code;
};

// Define Morse code table
struct MorseCode morseCodeTable[] = {
    {'A', ".-"},    {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
    {'E', "."},     {'F', "..-."}, {'G', "--."},  {'H', "...."},
    {'I', ".."},    {'J', ".---"}, {'K', "-.-"},  {'L', ".-.."},
    {'M', "--"},    {'N', "-."},   {'O', "---"},  {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},  {'S', "..."},  {'T', "-"},
    {'U', "..-"},   {'V', "...-"}, {'W', ".--"},  {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."},
    {' ', "/"}
};

#define MORSE_CODE_COUNT (sizeof(morseCodeTable) / sizeof(morseCodeTable[0]))

// Function prototypes 
void convertToMorse(const char *text);
const char* getMorseCode(char character);

int main() {
    char inputText[MAX_TEXT_LENGTH];

    printf("Enter text to convert to Morse code (max %d characters):\n", MAX_TEXT_LENGTH-1);
    
    // Get user input
    if (fgets(inputText, sizeof(inputText), stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(inputText);
        if (len > 0 && inputText[len - 1] == '\n') {
            inputText[len - 1] = '\0';
        }
        convertToMorse(inputText);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }
    return 0;
}

// Function to convert input text to Morse code
void convertToMorse(const char *text) {
    printf("Morse Code:\n");
    for (size_t i = 0; i < strlen(text); i++) {
        char ch = toupper(text[i]); // Convert character to upper case
        const char *morse = getMorseCode(ch);
        if (morse != NULL) {
            printf("%s ", morse);
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\n");
}

// Function to get the Morse code for a given character
const char* getMorseCode(char character) {
    for (size_t i = 0; i < MORSE_CODE_COUNT; i++) {
        if (morseCodeTable[i].character == character) {
            return morseCodeTable[i].code;
        }
    }
    return NULL; // If character not found
}