//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define ALPHABET_SIZE 26
#define CODE_LENGTH 5

// Morse code mapping
const char *morseCode[ALPHABET_SIZE] = {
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

// Function to convert text to Morse code
void textToMorse(const char *input, char *output) {
    int length = strlen(input);
    int pos = 0;

    for (int i = 0; i < length; ++i) {
        char ch = toupper(input[i]); // ignore case

        // if the character is a letter
        if (ch >= 'A' && ch <= 'Z') {
            // Find its Morse code equivalent
            int index = ch - 'A';
            // Append Morse code to output
            strcpy(&output[pos], morseCode[index]);
            pos += strlen(morseCode[index]);
            output[pos++] = ' '; // separate Morse codes by space
        } else if (ch == ' ') {
            // Handle spaces between words
            output[pos++] = '/'; // using '/' for space between words
            output[pos++] = ' ';
        } else {
            // Ignore characters not handled
            continue;
        }
    }
    
    output[pos] = '\0'; // end string
}

int main() {
    char input[256]; // Input string
    char output[1024]; // Output Morse code buffer

    printf("=== Welcome to the Text to Morse Code Converter ===\n");
    printf("Enter your text (press Enter to finish): ");
    
    // Read input text
    fgets(input, sizeof(input), stdin);
    
    // Clean up newline character at the end
    input[strcspn(input, "\n")] = 0;
    
    // Convert text to Morse code
    textToMorse(input, output);
    
    // Display the result
    printf("Morse Code Output:\n%s\n", output);
    
    return 0; // End of program
}