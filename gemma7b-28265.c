//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: synchronous
#include <stdio.h>
#include <string.h>

// Morse code table
char morse_code[10][4] = {
    {'.---', '-..---', '.-..---', '--..---'},
    {'-..', '...-', '-....', '---.'},
    {'.---', '-..---', '.-..---', '--..---'},
    {'.---', '-..---', '.-..---', '--..---'},
    {'.---', '-..---', '.-..---', '--..---'},
    {'-..', '...-', '-....', '---.'},
    {'.---', '-..---', '.-..---', '--..---'},
    {'-..', '...-', '-....', '---.'},
    {'.---', '-..---', '.-..---', '--..---'},
    {'.---', '-..---', '.-..---', '--..---'}
};

int main()
{
    char text[100] = "HELLO WORLD!";
    int i = 0;

    // Convert text to Morse code
    for (i = 0; text[i] != '\0'; i++)
    {
        switch (text[i])
        {
            case 'a':
                printf("%s ", morse_code[0][0]);
                break;
            case 'b':
                printf("%s ", morse_code[0][1]);
                break;
            case 'c':
                printf("%s ", morse_code[0][2]);
                break;
            case 'd':
                printf("%s ", morse_code[0][3]);
                break;
            case 'e':
                printf("%s ", morse_code[1][0]);
                break;
            case 'f':
                printf("%s ", morse_code[1][1]);
                break;
            case 'g':
                printf("%s ", morse_code[1][2]);
                break;
            case 'h':
                printf("%s ", morse_code[1][3]);
                break;
            case 'i':
                printf("%s ", morse_code[2][0]);
                break;
            case 'j':
                printf("%s ", morse_code[2][1]);
                break;
            case 'k':
                printf("%s ", morse_code[2][2]);
                break;
            case 'l':
                printf("%s ", morse_code[2][3]);
                break;
            case 'm':
                printf("%s ", morse_code[3][0]);
                break;
            case 'n':
                printf("%s ", morse_code[3][1]);
                break;
            case 'o':
                printf("%s ", morse_code[3][2]);
                break;
            case 'p':
                printf("%s ", morse_code[3][3]);
                break;
            case 'q':
                printf("%s ", morse_code[4][0]);
                break;
            case 'r':
                printf("%s ", morse_code[4][1]);
                break;
            case 's':
                printf("%s ", morse_code[4][2]);
                break;
            case 't':
                printf("%s ", morse_code[4][3]);
                break;
            case 'u':
                printf("%s ", morse_code[5][0]);
                break;
            case 'v':
                printf("%s ", morse_code[5][1]);
                break;
            case 'w':
                printf("%s ", morse_code[5][2]);
                break;
            case 'x':
                printf("%s ", morse_code[5][3]);
                break;
            case 'y':
                printf("%s ", morse_code[6][0]);
                break;
            case 'z':
                printf("%s ", morse_code[6][1]);
                break;
            case '1':
                printf("%s ", morse_code[7][0]);
                break;
            case '2':
                printf("%s ", morse_code[7][1]);
                break;
            case '3':
                printf("%s ", morse_code[7][2]);
                break;
            case '4':
                printf("%s ", morse_code[7][3]);
                break;
            case '5':
                printf("%s ", morse_code[8][0]);
                break;
            case '6':
                printf("%s ", morse_code[8][1]);
                break;
            case '7':
                printf("%s ", morse_code[8][2]);
                break;
            case '8':
                printf("%s ", morse_code[8][3]);
                break;
            case '9':
                printf("%s ", morse_code[9][0]);
                break;
            case '0':
                printf("%s ", morse_code[9][1]);
                break;
            default:
                printf("Invalid character\n");
                break;
        }
        printf(" ");
    }

    printf("\n");

    return 0;
}