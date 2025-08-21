//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Morse code representation for each letter and digit
const char* morseCode[] = {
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
        return morseCode[26 + (c - '0')]; // 26 for A-Z, 10 for 0-9
    }
    return ""; // Return empty string for unsupported characters
}

// Function to convert a string to Morse code
void textToMorse(const char* text, char* morseText) {
    int len = strlen(text);
    morseText[0] = '\0'; // Initialize output string

    for (int i = 0; i < len; i++) {
        if (text[i] == ' ') {
            strcat(morseText, "   "); // Add space between words
        } else {
            const char* morseChar = charToMorse(text[i]);
            strcat(morseText, morseChar);
            strcat(morseText, " "); // Add space between letters
        }
    }
}

// Function to prompt the user and get input text
void getUserInput(char* inputText) {
    printf("Enter text to convert to Morse code (max %d characters):\n", MAX_LENGTH-1);
    fgets(inputText, MAX_LENGTH, stdin);
    // Remove trailing newline
    size_t len = strlen(inputText);
    if (len > 0 && inputText[len - 1] == '\n') {
        inputText[len - 1] = '\0';
    }
}

// Function to display the Morse code
void displayMorseCode(const char* morseText) {
    printf("Morse Code: %s\n", morseText);
}

// Main function
int main() {
    char inputText[MAX_LENGTH];
    char morseText[MAX_LENGTH * 5]; // Allocate enough space for the output

    getUserInput(inputText);
    textToMorse(inputText, morseText);
    displayMorseCode(morseText);

    return 0;
}