//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: relaxed
#include <stdio.h>
#include <string.h>

#define MAX_Morse_CODE_LENGTH 20

char morse_code[MAX_Morse_CODE_LENGTH][4] = {
    {'.---', '-..---', '.-..---', '..---.'},
    {'.---', '-..---', '.-..---', '..---.'},
    {'.---', '...---', '.-..---', '..---.'},
    {'.---', '-..---', '.-..---', '..---.'},
    {'.---', '-..---', '.-..---', '..---.'},
    {'.---', '...---', '.-..---', '..---.'},
    {'-..---', '--..---', '.-..---', '..---.'},
    {'-..---', '--..---', '.-..---', '..---.'},
    {'-..---', '--..---', '.-..---', '..---.'},
    {'.---', '-..---', '.-..---', '..---.'}
};

int main()
{
    char text[] = "HELLO WORLD";
    char *ptext = text;

    while (*ptext)
    {
        char letter = *ptext;

        switch (letter)
        {
            case 'a':
            case 'A':
                printf("%s", morse_code[0]);
                break;
            case 'b':
            case 'B':
                printf("%s", morse_code[1]);
                break;
            case 'c':
            case 'C':
                printf("%s", morse_code[2]);
                break;
            case 'd':
            case 'D':
                printf("%s", morse_code[3]);
                break;
            case 'e':
            case 'E':
                printf("%s", morse_code[4]);
                break;
            case 'f':
            case 'F':
                printf("%s", morse_code[5]);
                break;
            case 'g':
            case 'G':
                printf("%s", morse_code[6]);
                break;
            case 'h':
            case 'H':
                printf("%s", morse_code[7]);
                break;
            case 'i':
            case 'I':
                printf("%s", morse_code[8]);
                break;
            case 'j':
            case 'J':
                printf("%s", morse_code[9]);
                break;
            case 'k':
            case 'K':
                printf("%s", morse_code[10]);
                break;
            default:
                printf("Error!");
                break;
        }

        ptext++;
    }

    return 0;
}