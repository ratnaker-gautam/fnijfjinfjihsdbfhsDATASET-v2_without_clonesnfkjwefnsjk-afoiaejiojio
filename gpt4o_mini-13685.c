//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Morse code representations of A-Z and 0-9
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

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    if (isalpha(c)) {
        return morseCode[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCode[c - '0' + 26]; // Numbers start after letters
    } else {
        return ""; // Unsupported characters get an empty string
    }
}

// Function to convert text to Morse code
void textToMorse(const char *text, char *output) {
    while (*text) {
        if (*text == ' ') {
            strcat(output, "   "); // Use three spaces for word separation
        } else {
            const char* morse = charToMorse(*text);
            strcat(output, morse);
            strcat(output, " "); // Space between letters
        }
        text++;
    }
}

// Main function
int main() {
    char text[256]; // Input text from user
    char output[1024] = ""; // Initialize output string for Morse code

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Enter some text (letters and numbers only, use spaces between words):\n");
    
    // Get user input
    if (fgets(text, sizeof(text), stdin) != NULL) {
        // Remove newline character from the end of the input
        text[strcspn(text, "\n")] = 0;
        
        // Convert text to Morse code
        textToMorse(text, output);
        
        // Output the result
        printf("Morse Code: %s\n", output);
    } else {
        fprintf(stderr, "Error reading input!\n");
    }

    return 0;
}