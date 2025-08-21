//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80

void itoa(int n, char *s)
{
    int i = 0;
    s[0] = '\0';
    while (n)
    {
        int digit = n % 10;
        n /= 10;
        s[i++] = digit + '0';
    }
    s[i] = '\0';
}

int main()
{
    char image[MAX_WIDTH * 2] = "-------------------------\r\n"
                                "                 /\r\n"
                                "                 /|\r\n"
                                "                 |||\r\n"
                                "                 \__) |\r\n"
                                "------------------------";

    char ascii_image[MAX_WIDTH * 2] = "";

    for (int i = 0; image[i] != '\0'; i++)
    {
        switch (image[i])
        {
            case '-':
                ascii_image[i] = '-';
                break;
            case '|':
                ascii_image[i] = '|';
                break;
            case '_':
                ascii_image[i] = '_';
                break;
            default:
                ascii_image[i] = ' ';
                break;
        }
    }

    printf("%s", ascii_image);

    return 0;
}