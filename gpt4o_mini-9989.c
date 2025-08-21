//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 255
#define MORSE_CODE_SIZE 36

// Morse code mapping for letters A-Z and digits 0-9
const char* morseCodes[MORSE_CODE_SIZE] = {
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
        return morseCodes[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCodes[26 + (c - '0')];
    }
    return " "; // Space for unsupported characters
}

// Function to convert a string to Morse code
void textToMorse(const char* text, char* output) {
    char buffer[BUFFER_SIZE] = "";
    int pos = 0;

    for(int i = 0; text[i] != '\0'; i++) {
        const char* morse = charToMorse(text[i]);
        if (strcmp(morse, " ") != 0) {
            // Append Morse code and add space
            snprintf(buffer + pos, BUFFER_SIZE - pos, "%s ", morse);
            pos += strlen(morse) + 1; // Move position forward
        }
        else {
            // Add additional space for unsupported characters
            snprintf(buffer + pos, BUFFER_SIZE - pos, "  "); 
            pos += 2; // Move position forward
        }
    }

    // Copy final result to output
    strncpy(output, buffer, BUFFER_SIZE);
}

// Main function
int main() {
    char input[BUFFER_SIZE];
    char output[BUFFER_SIZE * 2] = ""; // Output buffer to hold Morse code

    // Prompt user for input
    printf("Enter text to convert to Morse code: ");
    fgets(input, BUFFER_SIZE, stdin);
    
    // Remove newline character from input if present
    input[strcspn(input, "\n")] = 0;

    // Convert input text to Morse code
    textToMorse(input, output);
    
    // Print the Morse code result
    printf("Morse code: %s\n", output);
    
    return 0;
}