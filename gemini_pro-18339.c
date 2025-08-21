//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", "-----", ".----", "..---",
    "...--", "....-", ".....", "-....", "--...", "---..", "----.", "-----",
    "  ", NULL
};

// Convert a character to Morse code
char *char_to_morse(char c) {
    int i = 0;
    while (morse_table[i] != NULL) {
        if (c == morse_table[i][0]) {
            return morse_table[i];
        }
        i++;
    }
    return NULL;
}

// Convert a string to Morse code
char *string_to_morse(char *str) {
    int i, len = strlen(str);
    char *morse_code = malloc(len * 5 + 1);  // Each character can be up to 5 characters in Morse code
    morse_code[0] = '\0';
    for (i = 0; i < len; i++) {
        char *morse = char_to_morse(str[i]);
        if (morse != NULL) {
            strcat(morse_code, morse);
            strcat(morse_code, " ");
        }
    }
    return morse_code;
}

// Convert Morse code to a character
char morse_to_char(char *morse) {
    int i = 0;
    while (morse_table[i] != NULL) {
        if (strcmp(morse, morse_table[i]) == 0) {
            return morse_table[i][0];
        }
        i++;
    }
    return '\0';
}

// Convert Morse code to a string
char *morse_to_string(char *morse_code) {
    int len = strlen(morse_code);
    char *str = malloc(len + 1);
    str[0] = '\0';
    char *morse = strtok(morse_code, " ");
    while (morse != NULL) {
        char c = morse_to_char(morse);
        if (c != '\0') {
            strncat(str, &c, 1);
        }
        morse = strtok(NULL, " ");
    }
    return str;
}

int main() {
    char *str = "Hello World";
    char *morse_code = string_to_morse(str);
    printf("Morse code: %s\n", morse_code);
    char *decoded_str = morse_to_string(morse_code);
    printf("Decoded string: %s\n", decoded_str);
    free(morse_code);
    free(decoded_str);
    return 0;
}