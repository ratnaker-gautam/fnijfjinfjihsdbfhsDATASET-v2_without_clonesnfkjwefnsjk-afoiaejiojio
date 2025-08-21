//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

// Morse code dictionary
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

// Function prototypes
void toMorse(char *input, char *output);
void printMorse(char *morse);
void convertToUpper(char *str);

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 5]; // Assuming max length of morse for a single character

    printf("Enter a string to convert to Morse code: ");
    fgets(input, MAX_LENGTH, stdin);
    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Convert to Morse code
    toMorse(input, output);

    printf("Morse Code: ");
    printf("%s\n", output);

    return 0;
}

// Function to convert text to Morse code
void toMorse(char *input, char *output) {
    char *ptr = output;
    char ch;
    
    convertToUpper(input);

    for (int i = 0; input[i] != '\0'; i++) {
        ch = input[i];

        if (ch >= 'A' && ch <= 'Z') {
            // Append Morse code representation to output
            strcpy(ptr, morseCode[ch - 'A']);
            ptr += strlen(morseCode[ch - 'A']);
            *ptr++ = ' '; // Add space between letters
        } else if (ch == ' ') {
            *ptr++ = '/'; // Use '/' to represent space between words
            *ptr++ = ' ';
        }
    }
    *ptr = '\0'; // Null terminate the output string
}

// Function to convert input string to uppercase
void convertToUpper(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - ('a' - 'A');
        }
    }
}

// Optional: Function to print each morse character individually
void printMorse(char *morse) {
    printf("Morse Code Breakdown:\n");
    char *token = strtok(morse, " ");
    while (token != NULL) {
        printf("%s\n", token);
        token = strtok(NULL, " ");
    }
}