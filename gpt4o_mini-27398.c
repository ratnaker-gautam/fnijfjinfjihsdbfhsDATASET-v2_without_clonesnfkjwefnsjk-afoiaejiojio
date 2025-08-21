//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: recursive
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

// Morse code mapping
const char *morseCode[] = {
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
    "--.."  // Z
};

// Function to get Morse code for a character
const char* charToMorse(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return morseCode[ch - 'A'];
    } else if (ch >= 'a' && ch <= 'z') {
        return morseCode[ch - 'a'];
    } else if (ch == ' ') {
        return " "; // Space handling
    } else {
        return ""; // Invalid character
    }
}

// Recursive function to convert text to Morse code
void textToMorse(const char *text, int index) {
    if (index < strlen(text)) {
        const char *morse = charToMorse(text[index]);
        if (*morse) {
            printf("%s ", morse);
        }
        textToMorse(text, index + 1);
    }
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter text (A-Z, a-z, and spaces only): ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove newline character from end if present
    input[strcspn(input, "\n")] = 0;
    
    printf("Morse Code: ");
    textToMorse(input, 0);
    printf("\n");

    return 0;
}