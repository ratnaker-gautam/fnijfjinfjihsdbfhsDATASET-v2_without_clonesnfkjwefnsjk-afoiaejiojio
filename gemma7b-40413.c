//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void itoa(int n, char *s)
{
    int i = 0;
    char num[11];

    sprintf(num, "%d", n);
    while (num[i] != '\0')
    {
        s[i] = num[i];
        i++;
    }
    s[i] = '\0';
}

int main()
{
    char image[1000] = "Rar~r!M,qW|R,o_o/,nZvP$rF&hN,nLvbnR!~a,wA|rJ";
    char ascii_art[1000];
    int i = 0;

    for (i = 0; image[i] != '\0'; i++)
    {
        switch (image[i])
        {
            case 'R':
                ascii_art[i] = 'O';
                break;
            case 'M':
                ascii_art[i] = 'o';
                break;
            case 'q':
                ascii_art[i] = 'Q';
                break;
            case 'W':
                ascii_art[i] = 'O';
                break;
            case ',':
                ascii_art[i] = ',';
                break;
            case '/':
                ascii_art[i] = '/';
                break;
            case 'n':
                ascii_art[i] = 'N';
                break;
            case 'Z':
                ascii_art[i] = 'Z';
                break;
            case '$':
                ascii_art[i] = '$';
                break;
            case 'F':
                ascii_art[i] = 'F';
                break;
            case '&':
                ascii_art[i] = '&';
                break;
            case 'h':
                ascii_art[i] = 'H';
                break;
            case 'N':
                ascii_art[i] = 'N';
                break;
            case 'v':
                ascii_art[i] = 'V';
                break;
            case 'b':
                ascii_art[i] = 'B';
                break;
            case 'a':
                ascii_art[i] = 'A';
                break;
            case 'w':
                ascii_art[i] = 'W';
                break;
            case '|':
                ascii_art[i] = '|';
                break;
            default:
                ascii_art[i] = image[i];
                break;
        }
    }

    printf("%s\n", ascii_art);

    return 0;
}