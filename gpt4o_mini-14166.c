//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Morse code representation for each letter and number
const char* morseCode[] = {
    [0] = ".-",     // A
    [1] = "-...",   // B
    [2] = "-.-.",   // C
    [3] = "-..",    // D
    [4] = ".",      // E
    [5] = "..-.",   // F
    [6] = "--.",    // G
    [7] = "....",   // H
    [8] = "..",     // I
    [9] = ".---",   // J
    [10] = "-.-",   // K
    [11] = ".-..",  // L
    [12] = "--",    // M
    [13] = "-.",    // N
    [14] = "---",   // O
    [15] = ".--.",   // P
    [16] = "--.-",   // Q
    [17] = ".-.",   // R
    [18] = "...",   // S
    [19] = "-",     // T
    [20] = "..-",   // U
    [21] = "...-",  // V
    [22] = ".--",   // W
    [23] = "-..-",  // X
    [24] = "-.--",  // Y
    [25] = "--..",  // Z
    [26] = "-----", // 0
    [27] = ".----", // 1
    [28] = "..---", // 2
    [29] = "...--", // 3
    [30] = "....-", // 4
    [31] = ".....", // 5
    [32] = "-....", // 6
    [33] = "--...", // 7
    [34] = "---..", // 8
    [35] = "----."  // 9
};

// Translate a character to Morse code
const char* charToMorse(char c) {
    if (isalpha(c)) {
        return morseCode[toupper(c) - 'A'];
    }
    if (isdigit(c)) {
        return morseCode[c - '0' + 26];
    }
    return ""; // Return empty for unsupported characters
}

// Convert text to Morse code
void textToMorse(const char* text) {
    for (size_t i = 0; i < strlen(text); ++i) {
        const char* morse = charToMorse(text[i]);
        if (*morse != '\0') {
            printf("%s ", morse);
        } else if (text[i] == ' ') {
            printf("/ "); // Separator for words
        }
    }
    printf("\n");
}

// Main function to handle user input and output Morse code
int main() {
    char inputText[MAX_LENGTH];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Enter the text you want to convert (max %d characters): ", MAX_LENGTH-1);
    
    // Using fgets to read a line of input with spaces
    if (fgets(inputText, sizeof(inputText), stdin) != NULL) {
        // Remove newline character from inputText
        inputText[strcspn(inputText, "\n")] = 0; 

        printf("Morse Code: ");
        textToMorse(inputText);
    } else {
        fprintf(stderr, "Error reading input\n");
    }

    return 0;
}