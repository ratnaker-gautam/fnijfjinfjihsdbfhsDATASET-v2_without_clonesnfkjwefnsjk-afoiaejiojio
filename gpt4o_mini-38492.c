//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define CODE_LENGTH 5

// Define a structure for Morse Code mapping
typedef struct {
    char letter;
    char *morse;
} MorseCode;

// Morse Code representations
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
    {'8', "---.."}, {'9', "----."},

    {' ', "/"}, // Space
};

// Function prototypes
void printMorse(const char *input);
char* charToMorse(char letter);

int main() {
    char input[MAX_INPUT_LENGTH];
    
    printf("Welcome to the Morse Code Converter!\n");
    printf("Please enter text (up to %d characters) to convert to Morse Code:\n", MAX_INPUT_LENGTH - 1);
    
    // Read input
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Print the Morse Code
    printMorse(input);

    return 0;
}

// Convert each character to Morse Code and print
void printMorse(const char *input) {
    printf("Morse Code:\n");
    for (size_t i = 0; input[i] != '\0'; i++) {
        char letter = input[i];
        char *morseCode = charToMorse(letter);
        
        if (morseCode != NULL) {
            printf("%s ", morseCode);
        } else {
            printf("? "); // For unknown characters
        }
    }
    printf("\n");
}

// Convert a character to its Morse Code representation
char* charToMorse(char letter) {
    // Convert to uppercase for uniformity
    if (letter >= 'a' && letter <= 'z') {
        letter -= 32; // Convert lowercase to uppercase
    }

    for (size_t i = 0; i < sizeof(morseTable) / sizeof(MorseCode); i++) {
        if (morseTable[i].letter == letter) {
            return morseTable[i].morse;
        }
    }

    return NULL; // Not found in Morse table
}