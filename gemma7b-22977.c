//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: sophisticated
#include <stdio.h>
#include <string.h>

#define MAX_Morse_CODE_LENGTH 20

char morse_code[MAX_Morse_CODE_LENGTH][MAX_Morse_CODE_LENGTH] = {
    {'.---', '-..---', '.-..---', '--.---', '---..---', '.---..---', '-..---', '---.--', '---..---', '.'},
    {'-....', '..---', '.---', '.-..---', '--.---', '---..---', '.---..---', '-..---', '---.--', '---..---'},
    {'.', '..', '.---', '.-..', '--', '---', '.---..---', '-..---', '---.--', '---..---'}
};

char text_to_morse_code(char text) {
    switch (text) {
        case 'a':
            return morse_code[0][0];
        case 'b':
            return morse_code[0][1];
        case 'c':
            return morse_code[0][2];
        case 'd':
            return morse_code[0][3];
        case 'e':
            return morse_code[0][4];
        case 'f':
            return morse_code[0][5];
        case 'g':
            return morse_code[0][6];
        case 'h':
            return morse_code[0][7];
        case 'i':
            return morse_code[0][8];
        case 'j':
            return morse_code[0][9];
        case 'k':
            return morse_code[0][10];
        case 'l':
            return morse_code[0][11];
        case 'm':
            return morse_code[0][12];
        case 'n':
            return morse_code[0][13];
        case 'o':
            return morse_code[0][14];
        case 'p':
            return morse_code[0][15];
        case 'q':
            return morse_code[0][16];
        case 'r':
            return morse_code[0][17];
        case 's':
            return morse_code[0][18];
        case 't':
            return morse_code[0][19];
        case 'u':
            return morse_code[1][0];
        case 'v':
            return morse_code[1][1];
        case 'w':
            return morse_code[1][2];
        case 'x':
            return morse_code[1][3];
        case 'y':
            return morse_code[1][4];
        case 'z':
            return morse_code[1][5];
        default:
            return ' ';
    }
}

int main() {
    char text[] = "HELLO WORLD!";

    for (int i = 0; text[i] != '\0'; i++) {
        char morse_code_char = text_to_morse_code(text[i]);
        printf("%s ", morse_code_char);
    }

    printf("\n");

    return 0;
}