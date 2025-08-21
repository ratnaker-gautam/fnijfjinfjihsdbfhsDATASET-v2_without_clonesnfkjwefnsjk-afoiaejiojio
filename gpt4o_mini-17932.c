//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

// Define Morse code for each letter and digit
const char *morseCode[] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....",
    "..",   ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.",
    "--.-", ".-.",  "...",  "-",   "..-",   "...-",  ".--",  "-..-",
    "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...",
    "---..", "----."  // 0-9
};

char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
char digits[] = "0123456789";

// Function to convert a single character to Morse code
const char* charToMorse(char c) {
    c = toupper(c);
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26];
    } else {
        return NULL; // Return NULL for unsupported characters
    }
}

// Function to convert a string to Morse code
void stringToMorse(const char *input, char *output) {
    output[0] = '\0'; // Start empty

    for (size_t i = 0; i < strlen(input); i++) {
        const char* morseChar = charToMorse(input[i]);
        if (morseChar) {
            // Append Morse code to output
            strcat(output, morseChar);
            strcat(output, " "); // Add space between Morse characters
        } else if (input[i] == ' ') {
            strcat(output, "/ "); // Use '/' to indicate space between words
        }
    }
}

// Function to display Morse code
void displayMorse(const char *morse) {
    if (strlen(morse) == 0) {
        printf("No Morse code generated.\n");
        return;
    }
    printf("Morse Code: %s\n", morse);
}

// Main function to handle user input and conversion
int main() {
    char input[BUFFER_SIZE];
    char morseOutput[BUFFER_SIZE * 5]; // Extra space to accommodate Morse code

    printf("Welcome to the Morse Code Converter!\n");
    printf("Please enter a string (letters and digits only): ");
    
    // Read user input
    fgets(input, sizeof(input), stdin);
    
    // Remove any trailing newline character
    input[strcspn(input, "\n")] = 0;

    // Convert string to Morse code
    stringToMorse(input, morseOutput);

    // Display the generated Morse code
    displayMorse(morseOutput);

    return 0;
}