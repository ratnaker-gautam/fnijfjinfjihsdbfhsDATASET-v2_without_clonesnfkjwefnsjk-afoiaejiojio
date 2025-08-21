//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
const char *morse_codes[] = {
    ".-",     // A
    "-...",   // B
    "-.-.",   // C
    "-..",    // D
    ".",      // E
    "..-.",   // F
    "--.",    // G
    "....",   // H
    "..",     // I
    ".---",   // J
    "-.-",    // K
    ".-..",   // L
    "--",     // M
    "-.",     // N
    "---",    // O
    ".--.",   // P
    "--.-",   // Q
    ".-.",    // R
    "...",    // S
    "-",      // T
    "..-",    // U
    "...-",   // V
    ".--",    // W
    "-..-",   // X
    "-.--",   // Y
    "--..",   // Z
    "-----",  // 0
    ".----",  // 1
    "..---",  // 2
    "...--",  // 3
    "....-",  // 4
    ".....",  // 5
    "-....",  // 6
    "--...",  // 7
    "---..",  // 8
    "----.",  // 9
};

// Convert a single character to Morse code
char *char_to_morse(char c) {
    // Convert character to uppercase
    c = toupper(c);

    // Check if character is a valid letter or digit
    if (c >= 'A' && c <= 'Z') {
        return (char *)morse_codes[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return (char *)morse_codes[c - '0' + 26];
    } else {
        return NULL;
    }
}

// Convert a string to Morse code
char *string_to_morse(const char *str) {
    int len = strlen(str);
    char *morse_code = malloc((len * 5) + 1);  // Allocate enough space for the worst case
    int i;

    // Convert each character to Morse code and append it to the string
    for (i = 0; i < len; i++) {
        char *char_morse = char_to_morse(str[i]);
        if (char_morse != NULL) {
            strcat(morse_code, char_morse);
            strcat(morse_code, " ");  // Add a space between characters
        }
    }

    // Remove the trailing space
    morse_code[strlen(morse_code) - 1] = '\0';

    return morse_code;
}

// Print a string in Morse code
void print_morse(const char *str) {
    int len = strlen(str);
    int i;

    for (i = 0; i < len; i++) {
        if (str[i] == '.') {
            printf("· ");
        } else if (str[i] == '-') {
            printf("- ");
        } else if (str[i] == ' ') {
            printf("   ");
        }
    }

    printf("\n");
}

// Main function
int main() {
    char *text = "Hello World 123";
    char *morse_code = string_to_morse(text);

    printf("Text: %s\n", text);
    printf("Morse code: %s\n", morse_code);
    print_morse(morse_code);

    free(morse_code);

    return 0;
}