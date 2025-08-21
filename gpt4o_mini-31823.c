//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 1024

// Morse code representation for letters and digits
const char *morseCode[] = {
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
    "--..",  // Z
    "-----",  // 0
    ".----",  // 1
    "..---",  // 2
    "...--",  // 3
    "....-",  // 4
    ".....",  // 5
    "-....",  // 6
    "--...",  // 7
    "---..",  // 8
    "----."   // 9
};

// Function to convert a text message to Morse code
void textToMorse(const char *input, char *output) {
    output[0] = '\0'; // Initialize output string

    // Iterate through each character in the input
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = toupper(input[i]);

        // Check if character is a letter or digit
        if (ch >= 'A' && ch <= 'Z') {
            strcat(output, morseCode[ch - 'A']);
            strcat(output, " "); // Add space between letters
        } else if (ch >= '0' && ch <= '9') {
            strcat(output, morseCode[ch - '0' + 26]);
            strcat(output, " "); // Add space between digits
        } else if (ch == ' ') {
            strcat(output, "/ "); // Use "/" for space between words
        }
    }
}

// Function to get user input safely
void getUserInput(char *input) {
    printf("Enter a message to convert to Morse code: ");
    if (fgets(input, MAX_MESSAGE_LENGTH, stdin) != NULL) {
        // Remove the newline character at the end if it's there
        size_t len = strlen(input);
        if (len > 0 && input[len-1] == '\n') {
            input[len-1] = '\0';
        }
    }
}

// Main function
int main() {
    char input[MAX_MESSAGE_LENGTH];
    char output[MAX_MESSAGE_LENGTH * 6]; // Output can be longer due to Morse code

    // Get user input
    getUserInput(input);

    // Convert text to Morse code
    textToMorse(input, output);

    // Display the result
    printf("Morse Code: %s\n", output);

    return 0;
}