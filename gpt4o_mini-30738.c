//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    switch (toupper(c)) {
        case 'A': return ".-";
        case 'B': return "-...";
        case 'C': return "-.-.";
        case 'D': return "-..";
        case 'E': return ".";
        case 'F': return "..-.";
        case 'G': return "--.";
        case 'H': return "....";
        case 'I': return "..";
        case 'J': return ".---";
        case 'K': return "-.-";
        case 'L': return ".-..";
        case 'M': return "--";
        case 'N': return "-.";
        case 'O': return "---";
        case 'P': return ".--.";
        case 'Q': return "--.-";
        case 'R': return ".-.";
        case 'S': return "...";
        case 'T': return "-";
        case 'U': return "..-";
        case 'V': return "...-";
        case 'W': return ".--";
        case 'X': return "-..-";
        case 'Y': return "-.--";
        case 'Z': return "--..";
        case '0': return "-----";
        case '1': return ".----";
        case '2': return "..---";
        case '3': return "...--";
        case '4': return "....-";
        case '5': return ".....";
        case '6': return "-....";
        case '7': return "--...";
        case '8': return "---..";
        case '9': return "----.";
        case ' ': return " "; // Space is represented as space
        default: return ""; // Unknown characters ignored
    }
}

// Function to convert text to Morse code
void textToMorse(const char* text, char* morse) {
    morse[0] = '\0'; // Initialize morse as an empty string
    for (int i = 0; text[i] != '\0'; i++) {
        const char* morseChar = charToMorse(text[i]);
        
        if (*morseChar) {
            strcat(morse, morseChar); // Append Morse code
            strcat(morse, " "); // Separate Morse letters by a space
        }
    }
}

// Function to display the Morse code in a formatted way
void displayMorse(const char* morse) {
    printf("Text in Morse Code:\n");
    printf("%s\n", morse);
}

// Main function
int main() {
    char text[MAX_LENGTH];
    char morse[MAX_LENGTH * 5]; // Allocate more space for morse representation

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Enter the text (up to %d characters): ", MAX_LENGTH - 1);
    fgets(text, MAX_LENGTH, stdin);
    
    // Remove newline character from the input
    text[strcspn(text, "\n")] = 0;

    textToMorse(text, morse);
    displayMorse(morse);

    return 0;
}