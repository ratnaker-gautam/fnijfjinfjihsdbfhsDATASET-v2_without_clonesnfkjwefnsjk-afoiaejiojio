//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256

// Declare the Morse code representation for each character
const char *morse_code[] = {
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
    "----.", // 9
    "/",     // Space
};

void text_to_morse(char *text) {
    int len = strlen(text);
    printf("Morse Code Representation:\n");
    
    for (int i = 0; i < len; i++) {
        char c = toupper(text[i]); // Convert character to uppercase

        if (c >= 'A' && c <= 'Z') {
            // Print appropriate Morse code for the letter
            printf("%s ", morse_code[c - 'A']);
        } else if (c >= '0' && c <= '9') {
            // Print appropriate Morse code for the digit
            printf("%s ", morse_code[c - '0' + 26]);
        } else if (c == ' ') {
            // Print space for word separation
            printf("/ ");
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_LEN];
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter a string (up to 255 characters):\n");

    // Get user input
    fgets(input, MAX_LEN, stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;
    
    // Convert text to Morse code
    text_to_morse(input);

    return 0;
}