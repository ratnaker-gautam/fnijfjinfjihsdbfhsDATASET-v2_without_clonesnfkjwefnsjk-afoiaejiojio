//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1000

// Define a structure for Morse code
typedef struct {
    char character;
    char* code;
} MorseCode;

// Create a mapping of characters to Morse code
MorseCode morseTable[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
    {'E', "."}, {'F', "..-."}, {'G', "--."}, {'H', "...."},
    {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."},
    {'M', "--"}, {'N', "-."}, {'O', "---"}, {'P', ".--."},
    {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"},
    {'Y', "-.--"}, {'Z', "--.."}, {'0', "-----"}, {'1', ".----"},
    {'2', "..---"}, {'3', "...--"}, {'4', "....-"}, {'5', "....."},
    {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
    {' ', " "}, {'\n', "\n"}
};

// Function to find Morse code for a given character
char* getMorseCode(char c) {
    for (int i = 0; i < sizeof(morseTable)/sizeof(morseTable[0]); i++) {
        if (morseTable[i].character == c) {
            return morseTable[i].code;
        }
    }
    return NULL; // Return NULL if not found
}

// Main function to convert text to Morse code
int main() {
    char input[MAX_LEN];
    char output[MAX_LEN * 6]; // Assume a maximum of 6 times the input size for Morse code
    int outputIndex = 0;

    // Introduction
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Enter your text (max %d characters):\n", MAX_LEN);

    // Getting input from the user
    fgets(input, MAX_LEN, stdin);
    int len = strlen(input);

    // Process each character in the input
    for (int i = 0; i < len; i++) {
        char currentChar = input[i];
        char* morseChar = getMorseCode(currentChar);
        
        if (morseChar != NULL) {
            // Append the Morse code to the output string
            for (int j = 0; j < strlen(morseChar); j++) {
                output[outputIndex++] = morseChar[j];
            }
            // Add a space after each Morse letter representation
            output[outputIndex++] = ' ';
        } else {
            printf("Warning: Character '%c' not in Morse code table!\n", currentChar);
        }
    }

    // Null-terminate the output string
    output[outputIndex] = '\0';

    // Output the final Morse code
    printf("Morse Code:\n%s\n", output);
    
    return 0;
}