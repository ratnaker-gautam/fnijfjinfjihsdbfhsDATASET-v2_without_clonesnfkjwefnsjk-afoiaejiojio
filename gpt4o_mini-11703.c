//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MORSE_CODE_LENGTH 36

// Struct to hold characters and their Morse code representations
typedef struct {
    char letter;
    char *morse;
} MorseCode;

// Morse code representation for each character
MorseCode morse_codes[MORSE_CODE_LENGTH] = {
    {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
    {'E', "."},    {'F', "..-."}, {'G', "--."},  {'H', "...."},
    {'I', ".."},   {'J', ".---"}, {'K', "-.-"},  {'L', ".-.."},
    {'M', "--"},   {'N', "-."},   {'O', "---"},  {'P', ".--."},
    {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"},
    {'U', "..-"},  {'V', "...-"}, {'W', ".--"},  {'X', "-..-"},
    {'Y', "-.--"}, {'Z', "--.."},
    {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."},
    {'7', "--..."}, {'8', "---.."}, {'9', "----."},
    {'0', "-----"}
};

// Function to convert a character to Morse code
char* char_to_morse(char character) {
    for (int i = 0; i < MORSE_CODE_LENGTH; i++) {
        if (toupper(character) == morse_codes[i].letter) {
            return morse_codes[i].morse;
        }
    }
    return NULL; // Return NULL if character is not found
}

// Function to convert string to Morse code
void string_to_morse(const char *input, char *output) {
    output[0] = '\0'; // Initialize output string to empty
    int length = strlen(input);
    
    for (int i = 0; i < length; i++) {
        char *morse = char_to_morse(input[i]);
        if (morse != NULL) {
            strcat(output, morse); // Append Morse code to output
            strcat(output, " ");    // Add space for separation
        } else if (input[i] == ' ') {
            strcat(output, " / "); // Add separator for words
        }
    }
}

// Function to print Morse code in a structured format
void print_morse_code(const char *input) {
    char morse_output[1024];
    string_to_morse(input, morse_output);
    printf("Input String: \"%s\"\n", input);
    printf("Morse Code: %s\n", morse_output);
}

int main() {
    char input[256];

    printf("Welcome to the C Morse Code Converter!\n");
    printf("Enter a string to convert to Morse code (max 255 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove trailing newline character
    input[strcspn(input, "\n")] = 0;

    print_morse_code(input);
    
    printf("Thank you for using the Morse Code Converter!\n");
    return 0;
}