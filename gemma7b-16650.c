//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void text_to_ascii(char *text)
{
    int i, len = strlen(text);
    for (i = 0; i < len; i++)
    {
        switch (text[i])
        {
            case 'a':
            case 'A':
                printf("%c ", 97);
                break;
            case 'b':
            case 'B':
                printf("%c ", 98);
                break;
            case 'c':
            case 'C':
                printf("%c ", 99);
                break;
            case 'd':
            case 'D':
                printf("%c ", 100);
                break;
            case 'e':
            case 'E':
                printf("%c ", 101);
                break;
            case 'f':
            case 'F':
                printf("%c ", 102);
                break;
            case 'g':
            case 'G':
                printf("%c ", 103);
                break;
            case 'h':
            case 'H':
                printf("%c ", 104);
                break;
            case 'i':
            case 'I':
                printf("%c ", 105);
                break;
            case 'j':
            case 'J':
                printf("%c ", 106);
                break;
            case 'k':
            case 'K':
                printf("%c ", 107);
                break;
            case 'l':
            case 'L':
                printf("%c ", 108);
                break;
            case 'm':
            case 'M':
                printf("%c ", 109);
                break;
            case 'n':
            case 'N':
                printf("%c ", 110);
                break;
            case 'o':
            case 'O':
                printf("%c ", 111);
                break;
            case 'p':
            case 'P':
                printf("%c ", 112);
                break;
            case 'q':
            case 'Q':
                printf("%c ", 113);
                break;
            case 'r':
            case 'R':
                printf("%c ", 114);
                break;
            case 's':
            case 'S':
                printf("%c ", 115);
                break;
            case 't':
            case 'T':
                printf("%c ", 116);
                break;
            case 'u':
            case 'U':
                printf("%c ", 117);
                break;
            case 'v':
            case 'V':
                printf("%c ", 118);
                break;
            case 'w':
            case 'W':
                printf("%c ", 119);
                break;
            case 'x':
            case 'X':
                printf("%c ", 120);
                break;
            case 'y':
            case 'Y':
                printf("%c ", 121);
                break;
            case 'z':
            case 'Z':
                printf("%c ", 122);
                break;
            default:
                printf("%c ", 32);
                break;
        }
    }
    printf("\n");
}

int main()
{
    char text[] = "HELLO WORLD!";
    text_to_ascii(text);

    return 0;
}