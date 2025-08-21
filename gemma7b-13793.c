//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: safe
#include <stdio.h>
#include <string.h>

char morse_code[10][4] = {
    {'.---', '-..---', '.-..---', '..---'},
    {'.---', '-..---', '.-..---', '..---'},
    {'.---', '-..---', '.-..---', '..---'},
    {'.---', '-..---', '.-..---', '..---'},
    {'.---', '-..---', '.-..---', '..---'},
    {'-..---', '.---', '-..---', '..---'},
    {'-..---', '.---', '-..---', '..---'},
    {'-..---', '.---', '-..---', '..---'},
    {'.---', '-..---', '.-..---', '..---'},
    {'-..---', '.---', '-..---', '..---'}
};

int main() {
    char text[] = "HELLO WORLD";

    for (int i = 0; i < strlen(text); i++) {
        char letter = text[i];

        switch (letter) {
            case 'a':
            case 'A':
                printf("%s ", morse_code[0][0]);
                break;
            case 'b':
            case 'B':
                printf("%s ", morse_code[0][1]);
                break;
            case 'c':
            case 'C':
                printf("%s ", morse_code[0][2]);
                break;
            case 'd':
            case 'D':
                printf("%s ", morse_code[0][3]);
                break;
            case 'e':
            case 'E':
                printf("%s ", morse_code[1][0]);
                break;
            case 'f':
            case 'F':
                printf("%s ", morse_code[1][1]);
                break;
            case 'g':
            case 'G':
                printf("%s ", morse_code[1][2]);
                break;
            case 'h':
            case 'H':
                printf("%s ", morse_code[1][3]);
                break;
            case 'i':
            case 'I':
                printf("%s ", morse_code[2][0]);
                break;
            case 'j':
            case 'J':
                printf("%s ", morse_code[2][1]);
                break;
            case 'k':
            case 'K':
                printf("%s ", morse_code[2][2]);
                break;
            case 'l':
            case 'L':
                printf("%s ", morse_code[2][3]);
                break;
            case 'm':
            case 'M':
                printf("%s ", morse_code[3][0]);
                break;
            case 'n':
            case 'N':
                printf("%s ", morse_code[3][1]);
                break;
            case 'o':
            case 'O':
                printf("%s ", morse_code[3][2]);
                break;
            case 'p':
            case 'P':
                printf("%s ", morse_code[3][3]);
                break;
            case 'q':
            case 'Q':
                printf("%s ", morse_code[4][0]);
                break;
            case 'r':
            case 'R':
                printf("%s ", morse_code[4][1]);
                break;
            case 's':
            case 'S':
                printf("%s ", morse_code[4][2]);
                break;
            case 't':
            case 'T':
                printf("%s ", morse_code[4][3]);
                break;
            case 'u':
            case 'U':
                printf("%s ", morse_code[5][0]);
                break;
            case 'v':
            case 'V':
                printf("%s ", morse_code[5][1]);
                break;
            case 'w':
            case 'W':
                printf("%s ", morse_code[5][2]);
                break;
            case 'x':
            case 'X':
                printf("%s ", morse_code[5][3]);
                break;
            case 'y':
            case 'Y':
                printf("%s ", morse_code[6][0]);
                break;
            case 'z':
            case 'Z':
                printf("%s ", morse_code[6][1]);
                break;
            case ' ':
                printf("%s ", morse_code[7][0]);
                break;
            default:
                break;
        }
    }

    printf("\n");

    return 0;
}