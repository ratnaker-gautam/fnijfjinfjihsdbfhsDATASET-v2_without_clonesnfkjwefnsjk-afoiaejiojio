//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>

void text_to_ascii(char *text)
{
    int i, j, k;
    int text_length = strlen(text);

    for (i = 0; i < text_length; i++)
    {
        switch (text[i])
        {
            case 'a':
            case 'A':
                for (j = 0; j < 6; j++)
                {
                    for (k = 0; k < 2; k++)
                    {
                        printf("%c ", 219);
                    }
                    printf("%c ", 196);
                }
                break;
            case 'b':
            case 'B':
                for (j = 0; j < 6; j++)
                {
                    for (k = 0; k < 2; k++)
                    {
                        printf("%c ", 219);
                    }
                    printf("%c ", 197);
                }
                break;
            case 'c':
            case 'C':
                for (j = 0; j < 6; j++)
                {
                    for (k = 0; k < 2; k++)
                    {
                        printf("%c ", 219);
                    }
                    printf("%c ", 198);
                }
                break;
            default:
                printf("%c ", text[i] - 96 + 173);
        }
    }

    printf("\n");
}

int main()
{
    text_to_ascii("HELLO, WORLD!");

    return 0;
}