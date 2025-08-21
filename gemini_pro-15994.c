//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MORSE_CODE_LENGTH 256

// Morse code table
char *morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.",
     "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", ".----",
    "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----.", "-----", ".-", "-...", "-.-.",
    "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-",
    ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", ".-"
};

// Convert a character to morse code
char *char_to_morse(char c) {
    if (isalpha(c)) {
        c = toupper(c);
        return morse_code[c - 'A'];
    } else if (isdigit(c)) {
        return morse_code[c - '0' + 26];
    } else if (c == ' ') {
        return " ";
    } else {
        return "";
    }
}

// Convert a string to morse code
char *string_to_morse(char *str) {
    char *morse_code = malloc(MAX_MORSE_CODE_LENGTH * strlen(str));
    int i, j;
    for (i = 0, j = 0; str[i] != '\0'; i++) {
        char *morse = char_to_morse(str[i]);
        strcat(morse_code, morse);
        if (str[i] != ' ') {
            strcat(morse_code, " ");
        }
        j += strlen(morse) + 1;
    }
    return morse_code;
}

// Print the morse code
void print_morse_code(char *morse_code) {
    printf("%s\n", morse_code);
}

// Main function
int main() {
    char *str = "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG";
    char *morse_code = string_to_morse(str);
    print_morse_code(morse_code);
    free(morse_code);
    return 0;
}