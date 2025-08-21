//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024

// Morse Code representation as a struct
struct MorseCode {
    char character;
    const char *code;
};

// Morse code table
struct MorseCode morseTable[] = {
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},
    {'E', "."},     {'F', "..-."},  {'G', "--."},   {'H', "...."},
    {'I', ".."},    {'J', ".---"},  {'K', "-.-"},   {'L', ".-.."},
    {'M', "--"},    {'N', "-."},    {'O', "---"},   {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."},
    {' ', " "},     {'\0', NULL} // null character to terminate the array
};

// Function prototype
void convertToMorse(const char *input);

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Type your message below (max %d characters):\n", MAX_INPUT_LENGTH - 1);

    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Strip newline from fgets
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    printf("Converting your message to Morse Code...\n\n");
    convertToMorse(input);
    printf("\nThank you for using the Morse Code Converter!\n");

    return 0;
}

// Function to convert text to Morse code
void convertToMorse(const char *input) {
    printf("Your Morse Code:\n");

    for (size_t i = 0; i < strlen(input); i++) {
        // Convert current character to uppercase
        char currentChar = toupper(input[i]);
        int found = 0;

        // Search for Morse code representation
        for (int j = 0; morseTable[j].code != NULL; j++) {
            if (morseTable[j].character == currentChar) {
                printf("%s ", morseTable[j].code);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("  "); // Space for unmapped characters
        }
    }
    printf("\n");
}