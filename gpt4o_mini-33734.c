//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Defining Morse code representations for letters, numbers, and a few special characters
const char* morseCode[] = {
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

// Function to convert a character into Morse code
const char* charToMorse(char c) {
    // If the character is a space, return a special code
    if (c == ' ') {
        return " "; // Space in Morse code
    }
    
    // Convert letter to uppercase to match our Morse code array
    c = toupper(c);
    
    // If the character is a letter A-Z
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    }
    // If the character is a digit 0-9
    else if (c >= '0' && c <= '9') {
        return morseCode[26 + (c - '0')]; // The first 26 are letters, the next 10 are numbers
    }

    // Return NULL for unsupported characters
    return NULL;
}

// Function to convert a string to Morse code
void textToMorse(const char* text) {
    printf("Morse Code: ");
    for (int i = 0; text[i] != '\0'; i++) {
        const char* morse = charToMorse(text[i]); // Getting Morse code for each character
        if (morse) {
            printf("%s ", morse); // Print Morse code followed by a space
        } else {
            printf("? "); // Print '?' for unsupported characters
        }
    }
    printf("\n");
}

// Main function to drive the program
int main() {
    char input[256]; // Buffer to hold user input

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter your text (max 255 characters): ");
    
    // Ensuring the input is captured without overflow by using fgets
    if (fgets(input, sizeof(input), stdin)) {
        // Removing the newline character if present
        input[strcspn(input, "\n")] = 0;
        
        textToMorse(input); // Convert the input text to Morse code
    } else {
        printf("Failed to read input.\n");
    }
    
    return 0; // Successful completion of the program
}