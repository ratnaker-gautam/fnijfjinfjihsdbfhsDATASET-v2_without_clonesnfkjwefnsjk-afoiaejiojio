//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", "---.", "----", ".-.-",
    "--..--", ".-.--", "-.--.-", "-..--", "-.--.", "-..-.", ".-..", ".---",
    "-.-.-", "-.-..-", "---...", "-.-.--", ".-.-.-", ".-...", ".-.-.-.-",
    ".-....", "-...-", "-.-..", "-..-.", ".-..", "-..-", ".-", "--.", "...",
    "-", "..-", "-.--", "-..-", ".-.--", "-....", "-.--."
};

// Convert a character to Morse code
char *char_to_morse(char c) {
    if (c >= 'a' && c <= 'z') {
        c -= 32;
    }

    if (c >= 'A' && c <= 'Z') {
        return morse_table[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morse_table[c - '0' + 26];
    } else {
        return "";
    }
}

// Convert a string to Morse code
char *string_to_morse(char *s) {
    char *morse_code = malloc(strlen(s) * 5 + 1);
    int i, j;

    for (i = 0, j = 0; s[i] != '\0'; i++) {
        char *morse = char_to_morse(s[i]);
        strcat(morse_code, morse);
        strcat(morse_code, " ");
    }

    morse_code[strlen(morse_code) - 1] = '\0';

    return morse_code;
}

// Print Morse code
void print_morse_code(char *morse_code) {
    printf("%s\n", morse_code);
}

int main() {
    char *text = "Hello, world!";
    char *morse_code = string_to_morse(text);

    print_morse_code(morse_code);

    free(morse_code);

    return 0;
}