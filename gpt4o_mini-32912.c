//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Define Morse code for each letter and digit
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

// Function to convert a single character to Morse code
void charToMorse(char ch) {
    if (isalpha(ch)) {
        int index = toupper(ch) - 'A';
        printf("%s ", morseCode[index]);
    } else if (isdigit(ch)) {
        int index = ch - '0' + 26; // Shift for numbers
        printf("%s ", morseCode[index]);
    } else if (ch == ' ') {
        printf("/ "); // Space between words
    } else {
        printf("? "); // Unknown character
    }
}

// Function to convert a string to Morse code
void stringToMorse(const char* input) {
    printf("Morse Code: ");
    for (int i = 0; i < strlen(input); i++) {
        charToMorse(input[i]);
    }
    printf("\n");
}

// Main function where the magic begins
int main() {
    char input[256];

    // Welcome introduction
    printf("Welcome to the Magical Morse Code Translator!\n");
    printf("Type a message and see it transformed into dots and dashes.\n");
    printf("Type 'exit' to leave the magic realm.\n");

    // Loop to receive user input
    while (1) {
        printf("Enter your message: ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Thanks for using the Magical Morse Code Translator! Farewell!\n");
            break;
        }

        // Call function to convert and display Morse code
        stringToMorse(input);
    }

    return 0;
}