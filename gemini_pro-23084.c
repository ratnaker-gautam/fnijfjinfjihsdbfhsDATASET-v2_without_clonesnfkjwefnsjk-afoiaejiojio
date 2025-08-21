//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
char *morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",
    "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", "---", "----", ".-.-.-", "--..--", "...---...", "....--",
    "....-", "-----", "..--..", "-....-", "-.-.--", "--...--", "---...--", "....-...", ".....--", "------"
};

// Convert a character to Morse code
char *char_to_morse(char c) {
    if (c >= 'a' && c <= 'z') {
        return morse_code[c - 'a'];
    } else if (c >= 'A' && c <= 'Z') {
        return morse_code[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morse_code[c - '0' + 26];
    } else {
        return "";
    }
}

// Convert a string to Morse code
char *string_to_morse(char *s) {
    int len = strlen(s);
    char *morse_code = malloc(len * 5 + 1);
    int i;
    for (i = 0; i < len; i++) {
        strcat(morse_code, char_to_morse(s[i]));
        strcat(morse_code, " ");
    }
    morse_code[len * 5] = '\0';
    return morse_code;
}

// Print Morse code
void print_morse_code(char *morse_code) {
    int len = strlen(morse_code);
    int i;
    for (i = 0; i < len; i++) {
        if (morse_code[i] == '.') {
            printf("·");
        } else if (morse_code[i] == '-') {
            printf("－");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

// Main function
int main() {
    char *text = "Hello, world!";
    char *morse_code = string_to_morse(text);
    print_morse_code(morse_code);
    free(morse_code);
    return 0;
}