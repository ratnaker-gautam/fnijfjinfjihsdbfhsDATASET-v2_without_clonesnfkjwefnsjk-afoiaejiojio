//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 1000 // Maximum length for input text
#define MORSE_CODE_SIZE 36 // Size for alphanumeric characters

// Morse code representation for alphanumeric characters
const char* morse_code[MORSE_CODE_SIZE] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", "-----", ".----", "..---", 
    "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

// Function prototypes
void printMorse(char *text);
void toUpperCase(char *text);

int main() {
    char input[MAX];

    // Greeting and instructions
    printf("=========================================\n");
    printf("   Welcome to the Text to Morse Code    \n");
    printf("      Conversion Program (Shape-Shift)  \n");
    printf("=========================================\n");

    // Get input from user
    printf("Enter text (letters and numbers only): ");
    fgets(input, MAX, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    // Convert input to uppercase
    toUpperCase(input);

    // Converting text to Morse code
    printf("\nMorse Code Representation:\n");
    printMorse(input);

    return 0;
}

// Function to convert characters to Morse code
void printMorse(char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            // Alphabetic characters
            int index = text[i] - 'A'; // Convert 'A' to 0
            printf("%s ", morse_code[index]);
        } else if (isdigit(text[i])) {
            // Numeric characters
            int index = text[i] - '0' + 26; // Convert '0' to 26
            printf("%s ", morse_code[index]);
        } else if (text[i] == ' ') {
            // Space character
            printf("  "); // Indicate space with double gap
        } else {
            // Invalid character handling
            printf("\nInvalid character: '%c' - ignoring.\n", text[i]);
        }
    }
    printf("\n");
}

// Function to convert text to uppercase
void toUpperCase(char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        text[i] = toupper(text[i]);
    }
}