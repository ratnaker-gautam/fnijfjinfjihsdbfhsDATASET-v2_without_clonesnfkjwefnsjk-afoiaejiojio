//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Morse code representation for each character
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

// Function to convert character to Morse code
const char* charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= 'a' && c <= 'z') {
        return morseCode[c - 'a'];
    } else {
        return " "; // Return space for unsupported characters
    }
}

// Function to convert a given string to Morse code
void textToMorse(const char *text, char *output) {
    int outputIndex = 0;
    
    for (int i = 0; text[i] != '\0'; ++i) {
        // Convert character to Morse and append to output
        const char *morseChar = charToMorse(text[i]);
        
        // Append Morse code and a space between characters
        for (int j = 0; morseChar[j] != '\0'; ++j) {
            output[outputIndex++] = morseChar[j];
        }
        output[outputIndex++] = ' '; // Space between letters
    }
    
    output[outputIndex] = '\0'; // Null terminate the output string
}

// Main function to demonstrate the Morse code conversion
int main() {
    char inputText[256];
    char morseOutput[1024];
    
    printf("Enter a text to convert to Morse code (only A-Z, a-z):\n");
    fgets(inputText, sizeof(inputText), stdin);
    
    // Remove newline character from input
    inputText[strcspn(inputText, "\n")] = '\0';
    
    // Convert input text to Morse code
    textToMorse(inputText, morseOutput);
    
    // Print the resulting Morse code output
    printf("Morse Code:\n%s\n", morseOutput);
    
    return 0;
}