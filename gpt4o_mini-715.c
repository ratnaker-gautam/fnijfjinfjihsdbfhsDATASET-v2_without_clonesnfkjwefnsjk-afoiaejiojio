//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Morse code mappings for A-Z and 0-9
const char *morseCode[36] = {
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
void charToMorse(char c) {
    if (isalpha(c)) {
        printf("%s ", morseCode[toupper(c) - 'A']);
    } else if (isdigit(c)) {
        printf("%s ", morseCode[c - '0' + 26]);
    } else {
        printf("? "); // Unsupported character
    }
}

// Recursive function to convert a string to Morse code
void textToMorse(const char *text, int index) {
    if (index < strlen(text)) {
        charToMorse(text[index]);
        textToMorse(text, index + 1); // Recursive call with next index
    }
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter text to convert to Morse code: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0;

    printf("Morse code:\n");
    textToMorse(input, 0); // Start recursion with the first character

    printf("\n");
    return 0;
}