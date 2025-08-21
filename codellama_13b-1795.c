//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: Linus Torvalds
/*
 * A C program to convert text to Morse code in a Linus Torvalds style.
 */

#include <stdio.h>
#include <string.h>

#define MORSE_CODE_DASH '-'
#define MORSE_CODE_DOT '.'
#define MORSE_CODE_SPACE ' '
#define MORSE_CODE_NEWLINE '\n'

// Function to convert a character to Morse code
char* char_to_morse(char c) {
    switch (c) {
        case 'A': return ".-";
        case 'B': return "-...";
        case 'C': return "-.-.";
        case 'D': return "-..";
        case 'E': return ".";
        case 'F': return "..-.";
        case 'G': return "--.";
        case 'H': return "....";
        case 'I': return "..";
        case 'J': return ".---";
        case 'K': return "-.-";
        case 'L': return ".-..";
        case 'M': return "--";
        case 'N': return "-.";
        case 'O': return "---";
        case 'P': return ".--.";
        case 'Q': return "--.-";
        case 'R': return ".-.";
        case 'S': return "...";
        case 'T': return "-";
        case 'U': return "..-";
        case 'V': return "...-";
        case 'W': return ".--";
        case 'X': return "-..-";
        case 'Y': return "-.--";
        case 'Z': return "--..";
        case '1': return ".----";
        case '2': return "..---";
        case '3': return "...--";
        case '4': return "....-";
        case '5': return ".....";
        case '6': return "-....";
        case '7': return "--...";
        case '8': return "---..";
        case '9': return "----.";
        case '0': return "-----";
        default: return "";
    }
}

// Function to convert a string to Morse code
char* string_to_morse(char* s) {
    char* morse = malloc(strlen(s) * 10); // 10 is an estimate of the average Morse code length
    char* p = morse;
    for (int i = 0; i < strlen(s); i++) {
        char* code = char_to_morse(s[i]);
        strcpy(p, code);
        p += strlen(code);
        *p++ = MORSE_CODE_SPACE;
    }
    *p = '\0';
    return morse;
}

// Test function
void test(char* s) {
    char* morse = string_to_morse(s);
    printf("\"%s\" -> \"%s\"\n", s, morse);
    free(morse);
}

int main() {
    test("Hello, World!");
    test("The quick brown fox jumps over the lazy dog.");
    test("Linus Torvalds");
    return 0;
}