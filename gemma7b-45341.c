//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void text_to_ascii(char *text)
{
    int i = 0;
    char ascii_text[1000];

    for (i = 0; text[i] != '\0'; i++)
    {
        switch (text[i])
        {
            case 'a':
                ascii_text[i] = 97;
                break;
            case 'b':
                ascii_text[i] = 98;
                break;
            case 'c':
                ascii_text[i] = 99;
                break;
            case 'd':
                ascii_text[i] = 100;
                break;
            case 'e':
                ascii_text[i] = 101;
                break;
            case 'f':
                ascii_text[i] = 102;
                break;
            case 'g':
                ascii_text[i] = 103;
                break;
            case 'h':
                ascii_text[i] = 104;
                break;
            case 'i':
                ascii_text[i] = 105;
                break;
            case 'j':
                ascii_text[i] = 106;
                break;
            case 'k':
                ascii_text[i] = 107;
                break;
            case 'l':
                ascii_text[i] = 108;
                break;
            case 'm':
                ascii_text[i] = 109;
                break;
            case 'n':
                ascii_text[i] = 110;
                break;
            case 'o':
                ascii_text[i] = 111;
                break;
            case 'p':
                ascii_text[i] = 112;
                break;
            case 'q':
                ascii_text[i] = 113;
                break;
            case 'r':
                ascii_text[i] = 114;
                break;
            case 's':
                ascii_text[i] = 115;
                break;
            case 't':
                ascii_text[i] = 116;
                break;
            case 'u':
                ascii_text[i] = 117;
                break;
            case 'v':
                ascii_text[i] = 118;
                break;
            case 'w':
                ascii_text[i] = 119;
                break;
            case 'x':
                ascii_text[i] = 120;
                break;
            case 'y':
                ascii_text[i] = 121;
                break;
            case 'z':
                ascii_text[i] = 122;
                break;
            default:
                ascii_text[i] = 32;
                break;
        }
    }

    ascii_text[i] = '\0';

    printf("%s", ascii_text);
}

int main()
{
    char text[] = "Hello, world!";

    text_to_ascii(text);

    return 0;
}