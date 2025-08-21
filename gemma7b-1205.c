//Gemma-7B DATASET v1.0 Category: Cat Language Translator ; Style: irregular
#include <stdio.h>
#include <string.h>

void translate(char *source, char *target)
{
    int i = 0;
    int j = 0;
    char temp[100];

    while (source[i] != '\0')
    {
        switch (source[i])
        {
            case 'a':
                target[j] = 'a';
                break;
            case 'b':
                target[j] = 'b';
                break;
            case 'c':
                target[j] = 'c';
                break;
            case 'e':
                target[j] = 'e';
                break;
            case 'g':
                target[j] = 'g';
                break;
            case 'h':
                target[j] = 'h';
                break;
            case 'i':
                target[j] = 'i';
                break;
            case 'k':
                target[j] = 'k';
                break;
            case 'l':
                target[j] = 'l';
                break;
            case 'm':
                target[j] = 'm';
                break;
            case 'n':
                target[j] = 'n';
                break;
            case 'o':
                target[j] = 'o';
                break;
            case 'p':
                target[j] = 'p';
                break;
            case 'r':
                target[j] = 'r';
                break;
            case 's':
                target[j] = 's';
                break;
            case 't':
                target[j] = 't';
                break;
            case 'u':
                target[j] = 'u';
                break;
            case 'v':
                target[j] = 'v';
                break;
            case 'w':
                target[j] = 'w';
                break;
            case 'y':
                target[j] = 'y';
                break;
            case 'z':
                target[j] = 'z';
                break;
            default:
                target[j] = source[i];
                break;
        }

        i++;
        j++;
    }

    target[j] = '\0';
}

int main()
{
    char source[] = "Hello, world!";
    char target[100];

    translate(source, target);

    printf("%s", target);

    return 0;
}