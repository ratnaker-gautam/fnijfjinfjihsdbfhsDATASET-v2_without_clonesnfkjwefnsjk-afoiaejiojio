//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 100

// Morse Code dictionary
const char *morseCode[] = {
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
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----.", // 9
    " "      // space
};

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    if (isalpha(c)) {
        return morseCode[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCode[c - '0' + 26];  // Offset for numbers (A-Z = 26)
    } else if (c == ' ') {
        return morseCode[36];             // For space
    }
    return ""; // For unsupported characters
}

int main() {
    char input[MAX_INPUT];
    
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Type a message and watch it transform into Morse code!\n");
    printf("Type 'exit' to quit the program. Let's start:\n");

    while (1) {
        printf("\nEnter your text: ");
        fgets(input, sizeof(input), stdin);
        
        // Removing newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Keep spreading those dots and dashes!\n");
            break;
        }

        printf("Your Morse Code:\n");
        for (int i = 0; i < strlen(input); i++) {
            const char* morse = charToMorse(input[i]);
            if (morse[0] != '\0') {
                printf("%s ", morse);
            } else {
                printf("? "); // For unsupported characters
            }
        }
        printf("\n");
    }

    return 0;
}