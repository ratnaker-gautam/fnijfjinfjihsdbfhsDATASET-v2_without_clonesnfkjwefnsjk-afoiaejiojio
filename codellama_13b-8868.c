//Code Llama-13B DATASET v1.0 Category: Text to ASCII art generator ; Style: systematic
#include <stdio.h>

#define MAX_CHARS 100

void generate_ascii_art(char text[], int length) {
    int i, j;
    char ascii_art[MAX_CHARS];

    for (i = 0; i < length; i++) {
        switch (text[i]) {
            case 'A':
                ascii_art[i] = '*';
                break;
            case 'B':
                ascii_art[i] = 'o';
                break;
            case 'C':
                ascii_art[i] = '#';
                break;
            case 'D':
                ascii_art[i] = '+';
                break;
            case 'E':
                ascii_art[i] = '-';
                break;
            case 'F':
                ascii_art[i] = '/';
                break;
            case 'G':
                ascii_art[i] = '\\';
                break;
            case 'H':
                ascii_art[i] = '|';
                break;
            case 'I':
                ascii_art[i] = '_';
                break;
            case 'J':
                ascii_art[i] = '|';
                break;
            case 'K':
                ascii_art[i] = '|';
                break;
            case 'L':
                ascii_art[i] = '|';
                break;
            case 'M':
                ascii_art[i] = '|';
                break;
            case 'N':
                ascii_art[i] = '|';
                break;
            case 'O':
                ascii_art[i] = '|';
                break;
            case 'P':
                ascii_art[i] = '|';
                break;
            case 'Q':
                ascii_art[i] = '|';
                break;
            case 'R':
                ascii_art[i] = '|';
                break;
            case 'S':
                ascii_art[i] = '|';
                break;
            case 'T':
                ascii_art[i] = '|';
                break;
            case 'U':
                ascii_art[i] = '|';
                break;
            case 'V':
                ascii_art[i] = '|';
                break;
            case 'W':
                ascii_art[i] = '|';
                break;
            case 'X':
                ascii_art[i] = '|';
                break;
            case 'Y':
                ascii_art[i] = '|';
                break;
            case 'Z':
                ascii_art[i] = '|';
                break;
            default:
                ascii_art[i] = ' ';
                break;
        }
    }

    printf("%s\n", ascii_art);
}

int main() {
    char text[MAX_CHARS] = "HELLO WORLD";
    int length = strlen(text);

    generate_ascii_art(text, length);

    return 0;
}