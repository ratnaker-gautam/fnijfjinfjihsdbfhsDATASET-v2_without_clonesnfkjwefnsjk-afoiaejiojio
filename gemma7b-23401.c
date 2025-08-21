//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char c;
    int i = 0;
    FILE *fp;

    fp = fopen("syntax.c", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    c = fgetc(fp);
    while (c != EOF)
    {
        switch (c)
        {
            case '(':
            case ')':
            case '{':
            case '}':
            case '[':
            case ']':
                printf("Found bracket: %c\n", c);
                break;
            case ';':
                printf("Found semicolon: %c\n", c);
                break;
            case ',':
                printf("Found comma: %c\n", c);
                break;
            case '"':
            case '\'':
                printf("Found quote: %c\n", c);
                break;
            default:
                printf("Found character: %c\n", c);
                break;
        }

        c = fgetc(fp);
    }

    fclose(fp);

    return 0;
}