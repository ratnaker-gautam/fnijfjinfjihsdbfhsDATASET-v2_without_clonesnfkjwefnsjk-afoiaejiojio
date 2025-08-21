//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Morse code mapping
const char *morseCode[36] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-..-", "-.--", "--..",   // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."  // 0-9
};

// Function to convert a given character into Morse code
const char* charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26]; // Starting from index 26 for digits
    } else {
        return " "; // Return space for unsupported characters
    }
}

// Function to convert a given string to Morse code
void stringToMorse(const char *inputString, char *outputBuffer) {
    int len = strlen(inputString);
    int pos = 0; // Position in outputBuffer

    for (int i = 0; i < len; i++) {
        if (inputString[i] == ' ') {
            // If it's a space, add a separator for words
            outputBuffer[pos++] = '/';
            outputBuffer[pos++] = ' ';
            continue;
        }
        
        // Make the character uppercase for Morse conversion
        char upperChar = (inputString[i] >= 'a' && inputString[i] <= 'z') ? inputString[i] - 32 : inputString[i];
        const char *morseChar = charToMorse(upperChar);
        
        // Copy morse code to output buffer
        while (*morseChar) {
            outputBuffer[pos++] = *morseChar++;
        }
        outputBuffer[pos++] = ' '; // Space between letters
    }
    outputBuffer[pos] = '\0'; // Null-terminate the output string
}

// Artwork-inspired display function
void printArt(const char *morseString) {
    printf("\n✨ Morse Code Conversion Art ✨\n");
    printf("=================================\n");
    
    for (int i = 0; morseString[i] != '\0'; i++) {
        if (morseString[i] == '.') {
            printf("• ");
        } else if (morseString[i] == '-') {
            printf("— ");
        } else if (morseString[i] == ' ') {
            printf("/ ");
        } else {
            printf("  "); // For unsupported characters
        }
    }
    
    printf("\n=================================\n");
}

int main(void) {
    char inputString[MAX];
    char morseOutput[MAX * 6]; // Allocate enough space for morse code

    printf("💬 Welcome to the C to Morse Code Converter! 💬\n");
    printf("Please enter a message (letters and numbers only):\n");

    // Get user input
    fgets(inputString, sizeof(inputString), stdin);
    
    // Remove newline character from fgets
    inputString[strcspn(inputString, "\n")] = 0;

    // Convert to Morse code
    stringToMorse(inputString, morseOutput);

    // Print the Morse code with artistic flair
    printArt(morseOutput);
    
    printf("✨ Thank you for using the converter! ✨\n");
    
    return 0;
}