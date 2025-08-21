//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A structure to represent the Morse code mapping
typedef struct {
    char letter;
    char *morse;
} MorseCode;

// An array of Morse code representations for the English alphabet and digits
MorseCode morseTable[] = {
    {'A', ".-"},    {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},  {'E', "."},
    {'F', "..-."},  {'G', "--."},   {'H', "...."}, {'I', ".."},   {'J', ".---"},
    {'K', "-.-"},   {'L', ".-.."},  {'M', "--"},   {'N', "-."},   {'O', "---"},
    {'P', ".--."},  {'Q', "--.-"},  {'R', ".-."},  {'S', "..."},  {'T', "-"},
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},  {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."},  {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."},
    {'9', "----."}, {' ', "/"} // Space is represented by a '/'
};

// Function to retrieve Morse code for a given character
const char* getMorseCode(char c) {
    for (int i = 0; i < sizeof(morseTable) / sizeof(morseTable[0]); i++) {
        if (morseTable[i].letter == c) {
            return morseTable[i].morse;
        }
    }
    return ""; // Return empty string if not found
}

// Function to convert a string to Morse code
void stringToMorse(const char *input, char *output) {
    output[0] = '\0'; // Initialize output string
    for (int i = 0; input[i] != '\0'; i++) {
        const char *morse = getMorseCode(input[i]);
        strcat(output, morse);
        strcat(output, " "); // Add space between Morse letters
    }
}

// Function to convert input to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 32; // Convert to uppercase
        }
    }
}

// Main function to drive the program
int main() {
    char input[256];
    char morseOutput[1024];

    // Introduction to the program
    printf("Welcome to the Morse Code Converter!\n");
    printf("Please enter a string to convert (letters and digits only): ");

    // Read user input
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    // Convert input to uppercase for consistency
    toUpperCase(input);

    // Convert the string to Morse code
    stringToMorse(input, morseOutput);

    // Display Morse code output
    printf("Morse Code:\n%s\n", morseOutput);

    // Final statements
    printf("Thank you for using the Morse Code Converter! Goodbye!\n");
    return 0;
}