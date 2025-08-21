//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Define the Morse code mappings
char *morseCode[] = {
    ".-",    // A
    "-...",  // B
    "-.-.",  // C
    "-..",   // D
    ".",     // E
    "..-.",  // F
    "--.",   // G
    "....",  // H
    "..",    // I
    ".---",  // J
    "-.-",   // K
    ".-..",  // L
    "--",    // M
    "-.",    // N
    "---",   // O
    ".--.",  // P
    "--.-",  // Q
    ".-.",   // R
    "...",   // S
    "-",     // T
    "..-",   // U
    "...-",  // V
    ".--",   // W
    "-..-",  // X
    "-.--",  // Y
    "--.."   // Z
};

// Function to convert a character to Morse code
void charToMorse(char c) {
    if (isalpha(c)) {
        int index = toupper(c) - 'A'; // Get index for Morse code
        printf("%s ", morseCode[index]); // Print Morse code equivalent
    } else if (c == ' ') {
        // Print a slash for space
        printf("/ ");
    } else {
        printf("? "); // Unknown characters
    }
}

// Main function
int main() {
    char input[256]; // Buffer for input text

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter the text you want to convert:\n");

    // Read input from user
    fgets(input, sizeof(input), stdin);

    // Process each character in the input string
    printf("Morse Code: ");
    for (int i = 0; i < strlen(input); i++) {
        charToMorse(input[i]); // Convert each character to Morse code
    }
    printf("\n");

    printf("Thank you for using the converter!\n");

    return 0;
}