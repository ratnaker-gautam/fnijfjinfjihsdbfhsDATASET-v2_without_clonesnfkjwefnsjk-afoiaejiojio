//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Morse Code representations
const char *morseCode[] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-.", // F
    "--.",  // G
    "....", // H
    "..",   // I
    ".---", // J
    "-.-",  // K
    ".-..", // L
    "--",   // M
    "-.",   // N
    "---",  // O
    ".--.", // P
    "--.-", // Q
    ".-.",  // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--..", // Z
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----."  // 9
};

// Function to get the Morse code equivalent of a character
const char *getMorseCode(char c) {
    if (isalpha(c)) {
        return morseCode[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCode[c - '0' + 26]; // digits start from the 27th index
    } else {
        return " "; // For unsupported characters we return a space
    }
}

// Function to convert a string to Morse code
void convertToMorse(const char *input, char *output) {
    int index = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        const char *morseChar = getMorseCode(input[i]);
        if (strcmp(morseChar, " ") != 0) {
            // Append the morseChar and a space to the output
            for (int j = 0; morseChar[j] != '\0'; j++) {
                output[index++] = morseChar[j];
            }
            output[index++] = ' '; // Separate each Morse code with a space
        } else {
            // For unsupported characters just append a space
            output[index++] = ' ';
        }
    }
    output[index] = '\0'; // Null-terminate the output string
}

// Function to display the result
void displayResult(const char *input, const char *output) {
    printf("Original Text: \n%s\n", input);
    printf("\nMorse Code: \n%s\n", output);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH * 5]; // Allocate enough space for Morse code output

    printf("Welcome to the Morse Code Converter!\n");
    printf("Please enter the text you want to convert to Morse Code: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    
    // Remove newline character from input, if present
    input[strcspn(input, "\n")] = 0;

    // Convert input to Morse code
    convertToMorse(input, output);

    // Display the results
    displayResult(input, output);

    return 0;
}