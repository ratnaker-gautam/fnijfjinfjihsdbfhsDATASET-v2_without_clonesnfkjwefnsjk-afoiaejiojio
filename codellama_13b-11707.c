//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: modular
/*
 * text_to_morse.c
 *
 * A modular C program that converts text to Morse code.
 *
 * Author: [Your Name]
 * Date:   [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Morse code table
const char *morse_code_table[] = {
    ".-",   // A
    "-...", // B
    "-.-.",  // C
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
    ".--.",  // P
    "--.-",  // Q
    ".-.",   // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--.."  // Z
};

// Function to convert text to Morse code
void text_to_morse(char *text) {
    char *morse_code;
    int i, j;

    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; morse_code_table[j][0] != '\0'; j++) {
            if (text[i] == morse_code_table[j][0]) {
                morse_code = morse_code_table[j];
                break;
            }
        }
        printf("%s ", morse_code);
    }
    printf("\n");
}

int main() {
    char text[] = "HELLO WORLD";

    text_to_morse(text);

    return 0;
}