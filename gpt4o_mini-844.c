//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256

// Morse code representation for each letter and digit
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

// Function to print the morse code for a character
const char *getMorseCode(char ch) {
    if (isalpha(ch)) {
        return morseCode[toupper(ch) - 'A'];
    } else if (isdigit(ch)) {
        return morseCode[ch - '0' + 26];
    } else if (ch == ' ') {
        return " "; // space in Morse code
    }
    return ""; // for unsupported characters
}

void printMorseGuide() {
    printf("\nMorse Code Guide:\n");
    for (int i = 0; i < 26; ++i) {
        printf("%c: %s\n", 'A' + i, morseCode[i]);
    }
    for (int i = 0; i < 10; ++i) {
        printf("%d: %s\n", i, morseCode[i + 26]);
    }
    printf("Space: (represented as blank line)\n");
}

int main() {
    char input[MAX_INPUT];
    
    printf("Welcome to Text to Morse Code Converter!\n");
    printf("==========================================\n");
    
    // Showing Morse code guide
    printMorseGuide();
    
    printf("\nEnter the text to convert to Morse code: ");
    fgets(input, sizeof(input), stdin);
    
    // Removing newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
    
    printf("\nMorse Code Output:\n");
    
    // Converting text to Morse code
    for (int i = 0; i < strlen(input); ++i) {
        const char *morse = getMorseCode(input[i]);
        if (morse[0] != '\0') {
            printf("%s ", morse);
        }
    }
    printf("\n");
    
    return 0;
}