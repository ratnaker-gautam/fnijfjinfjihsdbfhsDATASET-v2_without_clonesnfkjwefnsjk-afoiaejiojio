//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code chart
char morse_code[][5] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", ".----", "..---", "...--",
    "....-", ".....", "-....", "--...", "---..", "----.", "-----", "......",
    "-...-", "-..-", "-.-..", "-....", "-...-", "..--.", ".-.-.", "---...",
    "-....", "..--.", ".-.-.", ".--.-", ".-..-", "-..-.", "-..--", "-....-",
    "..--.-", ".-.-.-", "-....-", "-.....", "-...--", "-....-", "-.....",
    "-....-"
};

// Convert a character to its Morse code representation
char *char_to_morse(char c) {
    if (c >= 'a' && c <= 'z') {
        c = c - 32;
    }
    if (c >= 'A' && c <= 'Z') {
        return morse_code[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morse_code[c - '0' + 26];
    } else if (c == ' ') {
        return " ";
    } else {
        return "";
    }
}

// Convert a string to its Morse code representation
char *string_to_morse(char *s) {
    char *morse_code = malloc(strlen(s) * 5 + 1);
    int i;
    int j = 0;
    for (i = 0; i < strlen(s); i++) {
        char *morse = char_to_morse(s[i]);
        if (strlen(morse) > 0) {
            strcpy(morse_code + j, morse);
            j += strlen(morse);
            morse_code[j++] = ' ';
        }
    }
    morse_code[j] = '\0';
    return morse_code;
}

// Convert a Morse code string to its ASCII representation
char *morse_to_string(char *s) {
    int i;
    int j = 0;
    int len = strlen(s);
    char *ascii_code = malloc(len / 5 + 1);
    for (i = 0; i < len; i++) {
        if (s[i] == ' ' && s[i + 1] == ' ') {
            i++;
            char c = 0;
            int count = 0;
            while (s[i] != ' ' && i < len) {
                if (s[i] == '.') {
                    c |= 1 << count;
                }
                count++;
                i++;
            }
            if (c >= 'A' && c <= 'Z') {
                c += 32;
            }
            ascii_code[j++] = c;
        }
    }
    ascii_code[j] = '\0';
    return ascii_code;
}

// Print a Morse code string
void print_morse(char *s) {
    int i;
    for (i = 0; i < strlen(s); i++) {
        if (s[i] == ' ') {
            printf(" ");
        } else if (s[i] == '.') {
            printf("·");
        } else if (s[i] == '-') {
            printf("-");
        }
    }
    printf("\n");
}

// Test the Morse code conversion functions
int main() {
    char *text = "Hello World";
    char *morse_code = string_to_morse(text);
    printf("Text: %s\n", text);
    printf("Morse code: ");
    print_morse(morse_code);
    char *ascii_code = morse_to_string(morse_code);
    printf("ASCII code: %s\n", ascii_code);
    return 0;
}