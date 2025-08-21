//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MORSE_CODE_LEN 100

// Morse code table
char *morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", "-.--", "-...", "-.--", ".-.-", "..--", ".-..-", "...--", "-....", "..---", "....-", ".....", "-....-", "--...", "---..", "----.", "-----"
};

// Character to Morse code conversion table
char *char_to_morse_code[] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", " ", ",", ".", "?", "/", "'", "(", ")", "&", ":", ";", "=", "+", "-", "_", "\"", "$", "@", "!", "\""
};

// Function to convert a character to Morse code
char *char_to_morse(char c) {
    int i;
    for (i = 0; i < 26; i++) {
        if (c == char_to_morse_code[i][0]) {
            return morse_code[i];
        }
    }
    for (i = 26; i < 37; i++) {
        if (c == char_to_morse_code[i][0]) {
            return morse_code[i];
        }
    }
    for (i = 37; i < 44; i++) {
        if (c == char_to_morse_code[i][0]) {
            return morse_code[i];
        }
    }
    return NULL;
}

// Function to convert a string to Morse code
char *string_to_morse(char *str) {
    char *morse_code = malloc(MAX_MORSE_CODE_LEN);
    int i, j;
    for (i = 0; i < strlen(str); i++) {
        char *c = char_to_morse(str[i]);
        if (c == NULL) {
            continue;
        }
        for (j = 0; j < strlen(c); j++) {
            morse_code[i * 4 + j] = c[j];
        }
        morse_code[i * 4 + j] = ' ';
    }
    morse_code[strlen(str) * 4] = '\0';
    return morse_code;
}

// Function to print Morse code
void print_morse_code(char *morse_code) {
    int i;
    for (i = 0; i < strlen(morse_code); i++) {
        printf("%c", morse_code[i]);
    }
    printf("\n");
}

int main() {
    char *str = "HELLO WORLD";
    char *morse_code = string_to_morse(str);
    print_morse_code(morse_code);
    free(morse_code);
    return 0;
}