//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: light-weight
#include <stdio.h>
#include <string.h>

#define MORSE_DASH '-'
#define MORSE_DOT '.'
#define MORSE_SPACE ' '

void morse_encode(char* text, char* morse) {
    int i, j;
    for (i = 0, j = 0; text[i] != '\0'; i++) {
        switch (text[i]) {
            case 'A':
            case 'E':
            case 'I':
            case 'O':
            case 'U':
                morse[j++] = MORSE_DOT;
                break;
            case 'B':
            case 'F':
            case 'P':
            case 'V':
                morse[j++] = MORSE_DOT;
                morse[j++] = MORSE_DASH;
                break;
            case 'C':
            case 'G':
            case 'J':
            case 'K':
            case 'Q':
            case 'S':
            case 'X':
            case 'Z':
                morse[j++] = MORSE_DASH;
                break;
            case 'D':
            case 'T':
            case 'L':
                morse[j++] = MORSE_DASH;
                morse[j++] = MORSE_DOT;
                break;
            case 'M':
            case 'N':
            case 'R':
                morse[j++] = MORSE_DASH;
                break;
            case 'H':
                morse[j++] = MORSE_DOT;
                morse[j++] = MORSE_DASH;
                morse[j++] = MORSE_DOT;
                morse[j++] = MORSE_DASH;
                break;
            case 'W':
            case 'Y':
                morse[j++] = MORSE_DOT;
                morse[j++] = MORSE_DASH;
                morse[j++] = MORSE_DOT;
                break;
            default:
                break;
        }
        if (text[i] != '\0') {
            morse[j++] = MORSE_SPACE;
        }
    }
    morse[j] = '\0';
}

int main() {
    char text[] = "Hello World";
    char morse[100];
    morse_encode(text, morse);
    printf("%s\n", morse);
    return 0;
}