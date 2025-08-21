//Gemma-7B DATASET v1.0 Category: Cat Language Translator ; Style: safe
#include <stdio.h>
#include <string.h>

void translate(char *str)
{
    char *ptr = str;
    char meow = 'M';
    char purr = 'P';
    char purr_down = 'D';
    char meows_down = 'S';

    while (*ptr)
    {
        switch (*ptr)
        {
            case 'a':
            case 'e':
            case 'i':
            case 'o':
            case 'u':
                *ptr = meow;
                break;
            case 'A':
            case 'E':
            case 'I':
            case 'O':
            case 'U':
                *ptr = purr;
                break;
            case 's':
            case 't':
            case 'x':
            case 'y':
            case 'z':
                *ptr = purr_down;
                break;
            case 'S':
            case 'T':
            case 'X':
            case 'Y':
            case 'Z':
                *ptr = meows_down;
                break;
            default:
                break;
        }
        ptr++;
    }
}

int main()
{
    char str[] = "Meow, purr, and meows down!";
    translate(str);
    printf("%s", str);

    return 0;
}