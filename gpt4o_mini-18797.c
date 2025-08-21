//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 256

// Morse code mapping for A-Z, 0-9 and some special characters
const char *morse_code_mapping[36] = {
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

// Function to get Morse code for a given character
const char* get_morse_code(char character) {
    if (isalpha(character)) {
        return morse_code_mapping[toupper(character) - 'A'];
    } else if (isdigit(character)) {
        return morse_code_mapping[26 + (character - '0')];
    } else if (character == ' ') {
        return " "; // Space between words
    }
    return ""; // Unrecognized character
}

// Function to convert a string to Morse code
void text_to_morse(const char *text, char *morse_output) {
    strcpy(morse_output, "");
    char morse_char[10];

    for (int i = 0; text[i] != '\0'; i++) {
        const char *morse = get_morse_code(text[i]);
        if (morse[0] != '\0') {
            strcat(morse_output, morse);
            strcat(morse_output, " "); // Space between characters
        }
    }
}

// Function to print Morse code
void print_morse_code(const char *morse_code) {
    printf("Morse Code: %s\n", morse_code);
}

int main() {
    char text[MAX_MESSAGE_LENGTH];
    char morse_output[MAX_MESSAGE_LENGTH * 5]; // Buffer to hold the Morse code output

    printf("Enter text to convert to Morse code (max %d characters):\n", MAX_MESSAGE_LENGTH - 1);
    fgets(text, MAX_MESSAGE_LENGTH, stdin);

    // Remove newline character if present
    text[strcspn(text, "\n")] = 0;

    // Convert the text to Morse code
    text_to_morse(text, morse_output);

    // Print the Morse code
    print_morse_code(morse_output);

    return 0;
}