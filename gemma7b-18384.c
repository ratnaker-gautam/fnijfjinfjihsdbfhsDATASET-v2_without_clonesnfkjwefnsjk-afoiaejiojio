//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: complete
#include <stdio.h>
#include <string.h>

char morse_code[4][4] = {
    {'.---', '-..---', '.-..', '-..'},
    {'.---', '..---', '.--.', '-..'},
    {'.---', '....-', '.-..', '-.'},
    {'.---', '....-', '.-.', '--.'}
};

void translate_text_to_morse(char text[])
{
    int i = 0;
    char word[20];
    char *p = text;

    while (*p)
    {
        word[i++] = *p;

        if (i == 20)
        {
            word[i] = '\0';
            translate_word_to_morse(word);
            i = 0;
        }

        p++;
    }

    word[i] = '\0';
    translate_word_to_morse(word);
}

void translate_word_to_morse(char word[])
{
    int i = 0;

    for (i = 0; word[i] != '\0'; i++)
    {
        switch (word[i])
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
                printf("%s ", morse_code[0][0] + morse_code[0][2] + morse_code[0][3]);
                break;
            case 'r':
                printf("%s ", morse_code[1][0] + morse_code[1][2]);
                break;
            case 's':
                printf("%s ", morse_code[1][0] + morse_code[1][1]);
                break;
            case 't':
                printf("%s ", morse_code[1][0]);
                break;
            case 'u':
                printf("%s ", morse_code[2][0] + morse_code[2][1]);
                break;
            case 'v':
                printf("%s ", morse_code[2][0] + morse_code[2][2]);
                break;
            case 'w':
                printf("%s ", morse_code[2][0] + morse_code[1][0]);
                break;
            case 'x':
                printf("%s ", morse_code[2][0] + morse_code[0][2]);
                break;
            case 'y':
                printf("%s ", morse_code[2][0] + morse_code[1][0] + morse_code[0][2]);
                break;
            case 'z':
                printf("%s ", morse_code[2][0] + morse_code[1][0] + morse_code[0][1]);
                break;
            default:
                printf("Invalid character");
                break;
        }

        if (word[i + 1] != '\0')
            printf(" ");
    }

    printf("\n");
}

int main()
{
    char text[] = "HELLO WORLD!";

    translate_text_to_morse(text);

    return 0;
}