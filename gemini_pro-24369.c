//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MORSE_DOT '.'
#define MORSE_DASH '-'
#define MORSE_SPACE ' '

// Morse code table
char morse_table[][5] = {
    {MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH}, // A
    {MORSE_DOT, MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH}, // B
    {MORSE_DASH, MORSE_DOT, MORSE_DASH, MORSE_DASH, MORSE_DASH}, // C
    {MORSE_DASH, MORSE_DASH, MORSE_DOT, MORSE_DASH, MORSE_DASH}, // D
    {MORSE_DOT, MORSE_DOT, MORSE_DOT, MORSE_DOT, MORSE_DASH}, // E
    {MORSE_DOT, MORSE_DOT, MORSE_DASH, MORSE_DOT, MORSE_DASH}, // F
    {MORSE_DASH, MORSE_DASH, MORSE_DOT, MORSE_DOT, MORSE_DASH}, // G
    {MORSE_DOT, MORSE_DOT, MORSE_DOT, MORSE_DOT, MORSE_DOT}, // H
    {MORSE_DOT, MORSE_DOT, MORSE_DOT, MORSE_DOT, MORSE_DOT}, // I
    {MORSE_DOT, MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH}, // J
    {MORSE_DASH, MORSE_DOT, MORSE_DASH, MORSE_DASH, MORSE_DOT}, // K
    {MORSE_DOT, MORSE_DASH, MORSE_DOT, MORSE_DOT, MORSE_DOT}, // L
    {MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH}, // M
    {MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH}, // N
    {MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH}, // O
    {MORSE_DOT, MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DOT}, // P
    {MORSE_DASH, MORSE_DASH, MORSE_DOT, MORSE_DASH, MORSE_DOT}, // Q
    {MORSE_DOT, MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DOT}, // R
    {MORSE_DOT, MORSE_DOT, MORSE_DOT, MORSE_DASH, MORSE_DASH}, // S
    {MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DOT, MORSE_DASH}, // T
    {MORSE_DOT, MORSE_DOT, MORSE_DASH, MORSE_DASH, MORSE_DASH}, // U
    {MORSE_DOT, MORSE_DOT, MORSE_DOT, MORSE_DASH, MORSE_DASH}, // V
    {MORSE_DOT, MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DASH}, // W
    {MORSE_DASH, MORSE_DOT, MORSE_DOT, MORSE_DASH, MORSE_DASH}, // X
    {MORSE_DASH, MORSE_DASH, MORSE_DASH, MORSE_DOT, MORSE_DASH}, // Y
    {MORSE_DASH, MORSE_DASH, MORSE_DOT, MORSE_DOT, MORSE_DASH}  // Z
};

// Convert a character to Morse code
char *to_morse(char character) {
    static char morse_code[6];
    int index = character - 'A';

    for (int i = 0; i < 5; i++) {
        morse_code[i] = morse_table[index][i];
    }
    morse_code[5] = '\0';
    return morse_code;
}

// Convert a string to Morse code
char *to_morse_string(char *text) {
    static char morse_string[1000];
    int length = strlen(text);
    int index = 0;

    for (int i = 0; i < length; i++) {
        char *morse_code = to_morse(text[i]);
        for (int j = 0; j < strlen(morse_code); j++) {
            morse_string[index++] = morse_code[j];
            morse_string[index++] = MORSE_SPACE;
        }
    }
    return morse_string;
}

// Print the Morse code
void print_morse(char *morse_code) {
    printf("%s\n", morse_code);
}

// Main function
int main() {
    char *text = "Elementary, my dear Watson!";

    char *morse_code = to_morse_string(text);
    print_morse(morse_code);

    return 0;
}