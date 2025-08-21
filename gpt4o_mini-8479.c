//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>

// Function prototypes
void textToMorse(const char *inputText);
void printMorse(char morseChar);
void convertCharToMorse(char c);

// Morse code mappings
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
    "--.."  // Z
};

// Corresponding ASCII values for uppercase letters
const int alphabetIndex = 65; // ASCII value of 'A'

// Function for converting text to Morse code
void textToMorse(const char *inputText) {
    printf("Input Text: %s\n", inputText);
    printf("Morse Code:\n");

    // Iterate through each character in the input string
    for (int i = 0; i < strlen(inputText); i++) {
        char currentChar = inputText[i];

        // Handle spaces and case conversion
        if (currentChar == ' ') {
            printf("   "); // Three spaces for word separation
        } else if (currentChar >= 'A' && currentChar <= 'Z') {
            convertCharToMorse(currentChar);
        } else if (currentChar >= 'a' && currentChar <= 'z') {
            convertCharToMorse(currentChar - 'a' + 'A');
        } else if (currentChar >= '0' && currentChar <= '9') {
            // Handle numeric characters specifically (only 0-9)
            printf("Invalid Character. Only alphabets and spaces are supported.\n");
            return;
        } else {
            printf("Invalid Character. Only alphabets and spaces are supported.\n");
            return;
        }
    }
    printf("\n");
}

// Function to print Morse code for a character
void convertCharToMorse(char c) {
    int index = c - alphabetIndex; // Calculate index for the alphabet
    printMorse(c);
    printf(" "); // Space between Morse characters
}

// Function to print Morse code representation
void printMorse(char morseChar) {
    if (morseChar >= 'A' && morseChar <= 'Z') {
        printf("%s", morseCode[morseChar - alphabetIndex]); 
    }
}

// Main function
int main() {
    char inputText[256]; // Buffer for input text

    // Prompt user for input
    printf("Enter the text you want to convert to Morse Code:\n");
    fgets(inputText, sizeof(inputText), stdin);
    
    // Remove newline character from input if present
    inputText[strcspn(inputText, "\n")] = 0;

    // Convert text to Morse code
    textToMorse(inputText);

    return 0;
}