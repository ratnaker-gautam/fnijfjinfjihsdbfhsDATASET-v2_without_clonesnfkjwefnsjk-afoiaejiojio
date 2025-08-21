//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", "..--", "-.--", "-....", "--...", "---..", "----.", ".-.-.-", "--..--", "..--..", ".-.-.", "..--.", ".--.-", "-...-", "-.--.", "-.-.-", ".----.", "..---", "...--", "....-", "...-.", ".-..-", "--.--", "-..-.", "-.--", "-....", "..--.-", ".-....", "..---", "...--", "....-", ".....", "-....-", ".-...-", "-....-", "--...--", "-.--.--", "---...", "--..--"
};

// Convert a character to Morse code
char *char_to_morse(char c) {
    if (c >= 'a' && c <= 'z') {
        return morse_table[c - 'a'];
    } else if (c >= 'A' && c <= 'Z') {
        return morse_table[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morse_table[c - '0' + 26];
    } else {
        return "";
    }
}

// Convert a string to Morse code
char *string_to_morse(char *str) {
    char *morse_code = malloc(strlen(str) * 5);
    int j = 0;
    for (int i = 0; i < strlen(str); i++) {
        char *c_morse = char_to_morse(str[i]);
        strcat(morse_code, c_morse);
        j += strlen(c_morse);
        morse_code[j++] = ' ';
    }
    morse_code[j - 1] = '\0';
    return morse_code;
}

// Convert Morse code to a character
char morse_to_char(char *morse_code) {
    for (int i = 0; i < 36; i++) {
        if (strcmp(morse_code, morse_table[i]) == 0) {
            if (i < 26) {
                return 'a' + i;
            } else if (i < 36) {
                return '0' + i - 26;
            } else {
                return '?';
            }
        }
    }
    return '?';
}

// Convert Morse code to a string
char *morse_to_string(char *morse_code) {
    char *str = malloc(strlen(morse_code) / 5);
    int j = 0;
    char *token = strtok(morse_code, " ");
    while (token != NULL) {
        str[j++] = morse_to_char(token);
        token = strtok(NULL, " ");
    }
    str[j] = '\0';
    return str;
}

// Main function
int main() {
    char str[] = "Hello, world!";
    char *morse_code = string_to_morse(str);
    printf("Morse code: %s\n", morse_code);
    char *decoded_str = morse_to_string(morse_code);
    printf("Decoded string: %s\n", decoded_str);
    return 0;
}