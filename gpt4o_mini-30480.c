//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Morse code representation
const char* morseCodeMapping[36] = {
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
    "-----",// 0
    ".----",// 1
    "..---",// 2
    "...--",// 3
    "....-",// 4
    ".....",// 5
    "-....",// 6
    "--...",// 7
    "---..",// 8
    "----." // 9
};

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCodeMapping[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCodeMapping[c - '0' + 26];
    } else {
        return ""; // For unsupported characters
    }
}

// Function to convert string to Morse code
void textToMorse(const char* text) {
    char upperText[256];
    strcpy(upperText, text);
    for (int i = 0; upperText[i]; i++) {
        upperText[i] = toupper(upperText[i]); // Convert to uppercase
    }
    
    printf("Morse Code:\n");
    for (int i = 0; upperText[i]; i++) {
        if (upperText[i] == ' ') {
            printf("   "); // Space between words
        } else {
            const char* morse = charToMorse(upperText[i]);
            if (morse[0] != '\0') {
                printf("%s ", morse); // Print Morse code
            }
        }
    }
    printf("\n");
}

// Main function
int main() {
    char inputText[256];
    
    // Welcome message
    printf("Welcome to the Text to Morse Code Converter!\n");
    
    // Get user input
    printf("Please enter the text you would like to convert (max 255 characters):\n");
    fgets(inputText, sizeof(inputText), stdin);
    
    // Remove newline character at the end if present
    size_t len = strlen(inputText);
    if (len > 0 && inputText[len - 1] == '\n') {
        inputText[len - 1] = '\0';
    }
    
    // Convert text to Morse code
    textToMorse(inputText);
    
    return 0;
}