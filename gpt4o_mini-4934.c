//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 100

// Morse code mapping for each letter and digit
const char *morse[] = {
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

const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

void printMorse(const char *str) {
    for(int i = 0; str[i] != '\0'; i++) {
        char ch = toupper(str[i]);
        const char *code = NULL;
        
        if (isalpha(ch)) {
            code = morse[ch - 'A'];
        } else if (isdigit(ch)) {
            code = morse[ch - '0' + 26]; // Adjust index for digits
        } else if (ch == ' ') {
            printf(" / "); // Space in Morse
            continue;
        }

        if (code != NULL) {
            printf("%s ", code);
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the C to Morse Code Translator!\n");
    printf("Enter the text you would like to convert to Morse code:\n");
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Strip newline character from input
        size_t len = strlen(input);
        if (len > 0 && input[len-1] == '\n') {
            input[len-1] = '\0';
        } 

        printf("Your input in Morse code is:\n");
        printMorse(input);
    } else {
        printf("Error reading input. Please try again.\n");
    }

    printf("Thank you for using Morse Code Translator!\n");
    return 0;
}