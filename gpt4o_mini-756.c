//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

// Morse code mapping
char *morseCode[36] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", "-----", ".----", "..---", 
    "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

// Function to convert character to index
int charToIndex(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    } else if (c >= '0' && c <= '9') {
        return c - '0' + 26; // Numbers start after letters
    } else {
        return -1; // Invalid character
    }
}

// Function to convert string to Morse code
void convertToMorse(char *input, char *output) {
    output[0] = '\0'; // Initializing output string
    char temp[10];
    
    for (int i = 0; i < strlen(input); i++) {
        char c = toupper(input[i]); // Convert to uppercase
        int index = charToIndex(c);
        if (index != -1) {
            strcat(output, morseCode[index]);
            strcat(output, " "); // Space between Morse characters
        } else if (c == ' ') {
            strcat(output, "/ "); // Slash for space between words
        } // Ignore invalid characters
    }
}

// Function to read user input
void readInput(char *input) {
    printf("Enter text to convert to Morse Code: ");
    fgets(input, MAX, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

// Function to output Morse code
void outputMorse(char *morse) {
    printf("Morse Code:\n%s\n", morse);
}

int main() {
    char input[MAX];
    char morseOutput[MAX * 5]; // Maximum space for morse code output
    
    readInput(input);
    convertToMorse(input, morseOutput);
    outputMorse(morseOutput);
    
    return 0;
}