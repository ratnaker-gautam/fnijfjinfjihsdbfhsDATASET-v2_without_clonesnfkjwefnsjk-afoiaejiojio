//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Morse code representation of letters and digits
const char* morse_code[] = {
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
    "----.", // 9
};

const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char digits[] = "0123456789";

// Function to convert text to Morse code
void text_to_morse(const char* text, char* morse_output) {
    morse_output[0] = '\0'; // Start with an empty output
    size_t length = strlen(text);

    for (size_t i = 0; i < length; i++) {
        char ch = text[i];

        // Handle spaces between words
        if (ch == ' ') {
            strcat(morse_output, "   "); // Three spaces for word separation
            continue;
        }

        // Convert the character to uppercase for consistent mapping
        if (ch >= 'a' && ch <= 'z') {
            ch -= 32;
        }

        // Find the Morse code for the character
        char* code = NULL;

        if (ch >= 'A' && ch <= 'Z') {
            code = (char*)morse_code[ch - 'A'];
        } else if (ch >= '0' && ch <= '9') {
            code = (char*)morse_code[26 + (ch - '0')]; // Offset for digits
        }

        if (code != NULL) {
            strcat(morse_output, code);
            strcat(morse_output, " "); // Space between codes
        }
    }
}

// Main function
int main() {
    // Create buffer for user input
    const int max_length = 255;
    char input[max_length];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter your text (in English) to convert:\n");
    fgets(input, max_length, stdin);
   
    // Remove trailing newline character from fgets
    input[strcspn(input, "\n")] = 0;

    // Creating a buffer for holding Morse code output
    char morse_output[max_length * 5]; // Each character could take up to 5 spaces

    // Call text_to_morse function
    text_to_morse(input, morse_output);

    // Present the result
    printf("Converted Morse Code:\n%s\n", morse_output);
    printf("Thank you for using the converter! Goodbye!\n");

    return 0;
}