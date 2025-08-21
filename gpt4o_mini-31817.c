//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 256
#define MORSE_CODE_LENGTH 5

// Morse code mappings for alphanumeric characters
char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

// Corresponding characters for Morse code
char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to convert a character to Morse code
void toMorse(char ch, char *output) {
    ch = toupper(ch); // Convert to uppercase

    for (int i = 0; i < strlen(characters); i++) {
        if (characters[i] == ch) {
            strcpy(output, morseCode[i]);
            return;
        }
    }
    // If character is not found in mappings, fill with a space
    output[0] = '\0';
}

// Function to convert a string to Morse code
void stringToMorse(const char *input, char *morseOutput) {
    char morseChar[MORSE_CODE_LENGTH];
    morseOutput[0] = '\0'; // Initialize output string

    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == ' ') {
            strcat(morseOutput, "/ "); // Use "/" to represent space between words
        } else {
            toMorse(input[i], morseChar);
            if (strlen(morseChar) > 0) {
                strcat(morseOutput, morseChar);
                strcat(morseOutput, " "); // Space between Morse characters
            }
        }
    }
}

// Function to print the Morse code output
void printMorseCode(const char *morseOutput) {
    printf("Morse Code: %s\n", morseOutput);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char morseOutput[MAX_INPUT_LENGTH * MORSE_CODE_LENGTH]; // Allocating enough space for the output

    // Getting user input
    printf("Enter a string (A-Z, 0-9, space separated): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove trailing newline character from fgets
    input[strcspn(input, "\n")] = 0;

    // Convert the string to Morse code
    stringToMorse(input, morseOutput);
    
    // Print the Morse code
    printMorseCode(morseOutput);

    return 0;
}