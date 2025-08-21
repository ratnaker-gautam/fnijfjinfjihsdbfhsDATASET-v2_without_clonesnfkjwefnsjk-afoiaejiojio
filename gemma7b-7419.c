//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: creative
#include <stdio.h>
#include <string.h>

char morse_code[26][4] = {
    {'.---', '-..', '.-', '...'},
    {'-.', '..---', '.-.', '...'},
    {'..', '---', '.---', '-..'},
    {'.', '...-', '...', '---'},
    {'---.', '.---', '.-..', '-.'},
    {'.-.', '...-', '..-.', '---'},
    {'.--', '---..', '.-.', '...'},
    {'..-', '---.', '.-', '...'},
    {'.--.', '---', '.-', '...'},
    {'..--', '---', '.-.', '...'},
    {'---', '.---', '.-.', '...'},
    {'-..', '---', '.--', '...'},
    {'-.--', '---', '.-', '...'},
    {'.--', '---', '.-.', '...'}
};

int main() {
    char text[100] = "Hello, world!";
    int i = 0;

    printf("Original text: %s\n", text);

    for (i = 0; text[i] != '\0'; i++) {
        switch (text[i]) {
            case 'a':
                printf("Morse code: %s\n", morse_code[0][0]);
                break;
            case 'b':
                printf("Morse code: %s\n", morse_code[0][1]);
                break;
            case 'c':
                printf("Morse code: %s\n", morse_code[0][2]);
                break;
            case 'd':
                printf("Morse code: %s\n", morse_code[0][3]);
                break;
            case 'e':
                printf("Morse code: ---\n");
                break;
            case 'f':
                printf("Morse code: %s\n", morse_code[1][0]);
                break;
            case 'g':
                printf("Morse code: %s\n", morse_code[1][1]);
                break;
            case 'h':
                printf("Morse code: %s\n", morse_code[1][2]);
                break;
            case 'i':
                printf("Morse code: .---\n");
                break;
            case 'j':
                printf("Morse code: %s\n", morse_code[2][0]);
                break;
            case 'k':
                printf("Morse code: %s\n", morse_code[2][1]);
                break;
            case 'l':
                printf("Morse code: %s\n", morse_code[2][2]);
                break;
            case 'm':
                printf("Morse code: %s\n", morse_code[2][3]);
                break;
            case 'n':
                printf("Morse code: -.\n");
                break;
            case 'o':
                printf("Morse code: ---\n");
                break;
            case 'p':
                printf("Morse code: %s\n", morse_code[3][0]);
                break;
            case 'q':
                printf("Morse code: %s\n", morse_code[3][1]);
                break;
            case 'r':
                printf("Morse code: %s\n", morse_code[3][2]);
                break;
            case 's':
                printf("Morse code: %%-\n");
                break;
            case 't':
                printf("Morse code: ---\n");
                break;
            case 'u':
                printf("Morse code: %s\n", morse_code[4][0]);
                break;
            case 'v':
                printf("Morse code: %s\n", morse_code[4][1]);
                break;
            case 'w':
                printf("Morse code: %s\n", morse_code[4][2]);
                break;
            case 'x':
                printf("Morse code: %s\n", morse_code[4][3]);
                break;
            case 'y':
                printf("Morse code: %s\n", morse_code[5][0]);
                break;
            case 'z':
                printf("Morse code: %s\n", morse_code[5][1]);
                break;
            default:
                printf("Morse code: Invalid character\n");
                break;
        }
    }

    printf("\n");

    return 0;
}