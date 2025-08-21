//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: mind-bending
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// An array of Morse code characters.
const char* morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",
    ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",
    "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..",
    ".----", "..---", "...--", "....-", ".....", "-....", "--...",
    "---..", "----.", "-----"
};

// An array of the corresponding ASCII characters.
const char* ascii_characters[] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I",
    "J", "K", "L", "M", "N", "O", "P", "Q", "R",
    "S", "T", "U", "V", "W", "X", "Y", "Z",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9"
};

// Converts a character to Morse code.
char* character_to_morse_code(char character) {
    for (int i = 0; i < 26; i++) {
        if (character == ascii_characters[i][0]) {
            return morse_code[i];
        }
    }
    for (int i = 26; i < 36; i++) {
        if (character == ascii_characters[i][0]) {
            return morse_code[i];
        }
    }
    return NULL;
}

// Converts a string to Morse code.
char* string_to_morse_code(char* string) {
    int length = strlen(string);
    char* morse_code = malloc(length * 5);
    for (int i = 0; i < length; i++) {
        char* character_morse_code = character_to_morse_code(string[i]);
        strcat(morse_code, character_morse_code);
        strcat(morse_code, " ");
    }
    return morse_code;
}

// Prints Morse code.
void print_morse_code(char* morse_code) {
    int length = strlen(morse_code);
    for (int i = 0; i < length; i++) {
        if (morse_code[i] == '.') {
            printf("·");
        } else if (morse_code[i] == '-') {
            printf("-");
        } else if (morse_code[i] == ' ') {
            printf(" ");
        }
    }
    printf("\n");
}

int main() {
    char* string = "SOS";
    char* morse_code = string_to_morse_code(string);
    print_morse_code(morse_code);
    return 0;
}