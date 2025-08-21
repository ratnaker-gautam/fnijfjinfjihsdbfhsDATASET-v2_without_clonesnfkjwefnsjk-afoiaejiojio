//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to hold Morse code representation of each character
typedef struct {
    char character;
    const char* morseCode;
} MorseCode;

// Defined Morse code for each alphabet and number
MorseCode morseCodeTable[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
    {'E', "."}, {'F', "..-."}, {'G', "--."}, {'H', "...."},
    {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."},
    {'M', "--"}, {'N', "-."}, {'O', "---"}, {'P', ".--."},
    {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"},
    {'Y', "-.--"}, {'Z', "--.."}, {'0', "-----"}, {'1', ".----"},
    {'2', "..---"}, {'3', "...--"}, {'4', "....-"}, {'5', "....."},
    {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
    {' ', "/"}  // Space is represented by '/'
};

// Function to get Morse code for a given character
const char* getMorseCode(char ch) {
    for (int i = 0; i < sizeof(morseCodeTable) / sizeof(MorseCode); i++) {
        if (toupper(ch) == morseCodeTable[i].character) {
            return morseCodeTable[i].morseCode;
        }
    }
    return ""; // Return an empty string if character not found
}

// Function to convert text to Morse code
void convertTextToMorse(const char* text) {
    printf("Morse Code: ");
    for (int i = 0; text[i] != '\0'; i++) {
        const char* morse = getMorseCode(text[i]);
        if (morse[0] != '\0') {
            printf("%s ", morse);
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\n");
}

// Function to remove newline character from input
void removeNewline(char* str) {
    char* pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

// Function to get user input
void getUserInput(char* buffer, size_t size) {
    printf("Enter the text to convert to Morse code: ");
    fgets(buffer, size, stdin);
    removeNewline(buffer);
}

// Main function
int main() {
    char inputText[256];

    // Get user input
    getUserInput(inputText, sizeof(inputText));

    // Convert to Morse code
    convertTextToMorse(inputText);

    return 0;
}